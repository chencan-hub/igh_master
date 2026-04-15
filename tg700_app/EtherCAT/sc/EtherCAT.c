#include "EtherCAT.h"
#include "sys/prctl.h"

#include "PiConfig.h"
#include "Io.h"
#include "led.h"
#include "zlog.h"
#include "canopen_config.h"

/*************************DC ctrl*********************************************/
#define SYNC_MASTER_TO_REF     0

static int64_t 	cycle_ns = PERIOD_NS; 
static int32_t  dc_diff_ns = 0;
static int64_t  system_time_base = 0LL;

/****************************************************************************/

//extern PI_Configuration Config;

struct timespec cycle_time = {0, PERIOD_NS};
struct timespec wakeup_time;
struct timespec correction_time;


pthread_mutex_t ecat_process_lock;
static uint8_t ecat_master_active = 0;

static ec_master_t *master = NULL;                                               
static ec_master_state_t g_master_state = {};

static ec_domain_t *domain1 = NULL;
static ec_domain_state_t domain1_state = {};
static ec_slave_config_t *sc_slave[10] = {
    NULL,  // slave0
    NULL,  // slave1
    NULL,  // slave2
    NULL,  // slave3
    NULL,  // slave4
    NULL,  // slave5
    NULL,  // slave6
    NULL,  // slave7
    NULL,  // slave8
    NULL   // slave9
};

uint64_t system_time_ns(void)
{
	uint64_t sys_time_ns = 0;
	struct timespec sys_time;
	clock_gettime(CLOCK_MONOTONIC, &sys_time);

    sys_time_ns = TIMESPEC2NS(sys_time);
	return sys_time_ns;
}

static Stats stats = {0, 0, 0, 1000000000L, 0};

void update_stats(long cur_cycle) 
{
    stats.count++;
    stats.total_ns += cur_cycle;
    if (cycle_ns > stats.max_ns) stats.max_ns = cur_cycle;
    if (cycle_ns < stats.min_ns) stats.min_ns = cur_cycle;

    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);

    if (now.tv_sec != stats.last_sec)
    {
        if (stats.count > 0) 
        {
            double avg = stats.total_ns / (double)stats.count / 1e6;
            //printf("[STAT] Avg=%.3fms Max=%.3fms Min=%.3fms count=%lu\n", avg, stats.max_ns/1e6, stats.min_ns/1e6, stats.count);
            if ((stats.max_ns/1e3 - 1000) > 100)
            {
				dzlog_warn("[STAT] Avg=%.3fms Max=%.3fms Min=%.3fms count=%lu\n", avg, stats.max_ns/1e6, stats.min_ns/1e6, stats.count);
            }
        }
        stats.count = 0;
        stats.total_ns = 0;
        stats.max_ns = 0;
        stats.min_ns = 1000000000L;
        stats.last_sec = now.tv_sec;
    }

    return;
}


void update_cycle_jitter(void)
{ 
	if (dc_diff_ns > 0)
	{
		system_time_base -= 1;
	}

	if (dc_diff_ns < 0)
	{
		system_time_base += 1;
	}

	if (system_time_base > PERIOD_NS/2)
	{
		system_time_base = PERIOD_NS/2;
	}

	if (system_time_base < -PERIOD_NS/2)
	{
		system_time_base = -PERIOD_NS/2;
	}

    cycle_time.tv_nsec = PERIOD_NS + system_time_base;

	return;
}

struct timespec timespec_add(struct timespec time1, struct timespec time2)
{
    struct timespec result;

    if ((time1.tv_nsec + time2.tv_nsec) >= NSEC_PER_SEC) {
        result.tv_sec = time1.tv_sec + time2.tv_sec + 1;
        result.tv_nsec = time1.tv_nsec + time2.tv_nsec - NSEC_PER_SEC;
    } else {
        result.tv_sec = time1.tv_sec + time2.tv_sec;
        result.tv_nsec = time1.tv_nsec + time2.tv_nsec;
    }

    return result;
}


void calc_cycle_offset(void)
{
    uint32_t ref_time = 0;
    int32_t diff_ns = 0;
    static uint64_t prev_app_time = 0;

    if(ecrt_master_reference_clock_time(master, &ref_time) < 0)
    {
		dzlog_error("ecrt_master_reference_clock_time fail.\n");
		return;
    }

    if (0 == prev_app_time)
    {
		prev_app_time = ref_time;
		return;
    }
    
    diff_ns = ref_time - (uint32_t)prev_app_time; //计算周期抖动
	dc_diff_ns = diff_ns - cycle_ns;

	if (g_master_state.al_states == EC_AL_STATE_OP)
	{
		 update_stats(diff_ns);
	}
	
    //printf("ref_time:%u, prev_app_time:%u, diff_ns:%d\n", ref_time, (uint32_t)prev_app_time, dc_diff_ns);
	prev_app_time = ref_time;

    return;
}


void check_domain1_state(void)
{
	int slave_count = 0;
	static uint8_t is_op = 0;
	static uint32_t frame_lost_count = 0;
    ec_domain_state_t ds;
    uint32_t expect_working_counter = 0;

    
	slave_count = ect_get_slave_count();
	expect_working_counter = slave_count * 3;
	
    ecrt_domain_state(domain1, &ds);

    if (ds.working_counter != domain1_state.working_counter)
    {
        dzlog_info("Domain1: WKC %u.\n", ds.working_counter);
    }

    if (ds.wc_state != domain1_state.wc_state)
    {
        //zlog_info("Domain1: State %u.\n", ds.wc_state);
    }

    if (g_master_state.al_states == EC_AL_STATE_OP)
    {
		is_op = 1;
    }

    if (is_op == 1 && (ds.working_counter != expect_working_counter))
    {
		frame_lost_count++;
		dzlog_error("datagram skipped %u times.\n", frame_lost_count);
    }
   
    domain1_state = ds;
    return;
}


uint16_t check_master_state(void)
{
    ec_master_state_t ms;

    ecrt_master_state(master, &ms);

    if (ms.slaves_responding != g_master_state.slaves_responding) 
    {
        dzlog_info("scan %u slave(s).\n", ms.slaves_responding);
    }
    
    if (ms.al_states != g_master_state.al_states) 
    {
        dzlog_info("master AL states: 0x%02X.\n", ms.al_states);

        if(ms.al_states == EC_AL_STATE_OP)
        {
			led_run_enable(1);
			led_alarm_enable(0);
        }
        else
        {
			led_run_enable(0);
			led_alarm_enable(1);
        }
    }
    
    if (ms.link_up != g_master_state.link_up)
    {
        dzlog_info("Link is %s.\n", ms.link_up ? "up" : "down");
    }
    

    g_master_state = ms;

    return ms.al_states;
}


void check_slave_config_states(void)
{
	static uint16_t old_al_states = 0;
	int i = 0;
	int slave_count = 0;
	static ec_slave_config_state_t old_slave_cfg[MAX_SLAVES];
    ec_slave_config_state_t slave_cfg[MAX_SLAVES];
	
	slave_count = ect_get_slave_count();

	for (i = 0; i < slave_count; i++)
	{
		ecrt_slave_config_state(sc_slave[i], &slave_cfg[i]);

		if (slave_cfg[i].al_state != old_slave_cfg[i].al_state) 
	    {
	        dzlog_info("slave %d: State 0x%02X.\n", i, slave_cfg[i].al_state);
	    }
	    
	    if (slave_cfg[i].online != old_slave_cfg[i].online) 
	    {
	        dzlog_info("slave %d: %s.\n", i, slave_cfg[i].online ? "online" : "offline");
	    }
	    
	    if (slave_cfg[i].operational != old_slave_cfg[i].operational) 
	    {
	        //printf("slave %d: %soperational.\n", i, slave_cfg[i].operational ? "" : "Not ");
	    }

	    memcpy(&old_slave_cfg[i], &slave_cfg[i], sizeof(ec_slave_config_state_t));
	}

    return;
}

void hex_debug(uint8_t*date, uint16_t date_len)
{
	int i = 0;

	for(i = 0; i < date_len; i++)
	{
		if(i % 8 == 0)
		{
			printf(" ");
		}
		
		if(i % 16 == 0)
		{
			printf("\n");
		}
		
		printf("%02x ", date[i]);
	}

	printf("\n");
	return;
}


void hex_debug_process_data(void)
{
	int i = 0;
	uint8_t*date = domain1_pd;
	uint16_t date_len = domain1_data_size;

	for(i = 0; i < date_len; i++)
	{
		if(i % 8 == 0)
		{
			printf(" ");
		}
		
		if(i % 16 == 0)
		{
			printf("\n");
		}
		
		printf("%02x ", date[i]);
	}

	printf("\n");
	return;
}


uint16_t swap_high_low_bytes(uint16_t value) 
{
    return (value << 8) | (value >> 8);  // 16位移位，自动截断高位
}

void bind_to_core(int core_id)
{
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    
    pthread_t current_thread = pthread_self();
    if (pthread_setaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset) != 0) 
    {
        dzlog_error("pthread_setaffinity_np failed.\n");
    }
}

int tgic_ecat_master_write_slave_sdo(uint16_t slave_pos, 
											uint16_t index,
											uint8_t subindex, 
											const uint8_t *data,
											size_t data_size)
{
	int result = 0;
	uint32_t abort_code = 0;
	
	result = ecrt_master_sdo_download(master, slave_pos, index, subindex, data, data_size, &abort_code);
	if (result < 0)
	{
		dzlog_error("slave %d sdo write fial index:0x%x subindex:0x%x abort_code:0x%x\n", slave_pos, index, subindex, abort_code);
		return -1;
	}

	return 0;
}

int tgic_ecat_master_read_slave_sdo(uint16_t slave_pos, 
											uint16_t index,
											uint8_t subindex, 
											uint8_t *data,
											size_t data_size)
{	
	int result = 0;
	uint32_t abort_code = 0;
	size_t result_size = 0;
	
	result = ecrt_master_sdo_upload(master, slave_pos, index, subindex, data, data_size, &result_size, &abort_code);
	if (result < 0)
	{
		dzlog_error("slave %d sdo read fial index:0x%x subindex:0x%x abort_code:0x%x\n", slave_pos, index, subindex, abort_code);
		return -1;
	}

	return result_size;
}


int tgic_ecat_master_slave_scan_module(ec_master_t *pmaster)
{
	int i = 0;
	int j = 0;
	int ret = 0;
	int slave_count = 0;
	ec_master_info_t master_info;
	uint8_t sdo_data8 = 0;
	uint32_t sdo_data32 = 0;

	if (!pmaster)
	{
		dzlog_error("pmaster is NULL\n");
		return -1;
	}

	slave_count = ect_get_slave_count();

	ret = ecrt_master(pmaster, &master_info);
	if (ret != 0)
	{
		dzlog_error("get master info fail.\n");
		return -1;
	}

	if (master_info.slave_count != slave_count)
	{
		dzlog_error("eni slave num not match。 eni %d / scan %d.\n", slave_count, master_info.slave_count);
		return -1;
	}

	for (i = 0; i < slave_count; i++)
	{
		if (slaves[i].product_code == R_CE0200A)
		{
			tgic_ecat_master_read_slave_sdo(i, 0xF050, 0x00, (uint8_t*)&sdo_data8, sizeof(sdo_data8));
			slaves[i].module_num = sdo_data8;
			dzlog_info("slave %d scan module_num:%d\n", i, slaves[i].module_num);
			if(slaves[i].module_num > MAX_MODULE)
			{
				dzlog_error("slave %d module_num:%d error\n", i, slaves[i].module_num);
				continue;
			}
			
			for (j = 0; j < slaves[i].module_num; j++)
			{
				tgic_ecat_master_read_slave_sdo(i, 0xF050, j+1, (uint8_t*)&sdo_data32, sizeof(sdo_data32));
				slaves[i].module_type[j] = sdo_data32;
				dzlog_info("scan module_type 0x%x\n", slaves[i].module_type[j]);
				usleep(100 * 1000);
			}
		}
	}
	 
	return 0;
}


int tgic_ecat_process_data_map(const ec_domain_t *domain)
{
	int i = 0;
	int slave_count = 0;
	uint16_t process_data_size = 0;
	uint8_t *process_data = NULL;
	uint8_t *cur_data = NULL;
	uint16_t output_data_size = 0;
	uint16_t input_data_size = 0;
	uint16_t rce_0200a_idx = 0;
	uint16_t rop_0100a_idx = 0;
	

	if (!domain)
	{
		dzlog_error("domain is NULL\n");
		return -1;
	}

	process_data_size = ecrt_domain_size(domain);
	domain1_data_size = process_data_size;
	
	process_data = ecrt_domain_data(domain);
	if (!process_data || process_data_size == 0) 
    {
    	dzlog_error("ecrt_domain_data fail...\n");
        return -1;
    }

    dzlog_info("process_data_size:%d\n", process_data_size);
	slave_count = ect_get_slave_count();
    for (i = 0; i < slave_count; i++)
	{
		input_data_size += slaves[i].input_bytes;
		output_data_size += slaves[i].output_bytes;
	}

	dzlog_info("output_data_size:%u input_data_size:%d\n", output_data_size, input_data_size);
	if (input_data_size + output_data_size != process_data_size)
	{
		dzlog_error("eni process_data_size %d / %d\n", input_data_size + output_data_size, process_data_size);
        return -1;
	}
    
	cur_data = process_data;
	for (i = 0; i < slave_count; i++)
	{
		dzlog_info("================slave %d===================\n", i);
		dzlog_info("slave %d output_bytes:%d, input_bytes:%d\n", i, slaves[i].output_bytes, slaves[i].input_bytes);
		if (slaves[i].product_code == R_CE0200A)
		{
			tgic_ecat_map_RCE0200A(rce_0200a_idx, &slaves[i], cur_data);
			rce_0200a_idx++;
		}
		else if(slaves[i].product_code == R_OP0100A)
		{
			tgic_ecat_map_ROP0100A(rop_0100a_idx, &slaves[i], cur_data);
			rop_0100a_idx++;
		}
		else
		{
			dzlog_warn("product_code 0x%x ni find\n", slaves[i].product_code);
		}

		cur_data += (slaves[i].output_bytes + slaves[i].input_bytes);
	}

	return 0;
}


int tgic_ecat_master_slave_config(ec_master_t *pmaster)
{
	int i = 0;
	int slave_count = 0;

	if (!pmaster)
	{
		dzlog_error("pmaster is NULL\n");
		return -1;
	}

	slave_count = ect_get_slave_count();
	for (i = 0; i < slave_count; i++)
	{
		//printf("slave %d config vendor_id:0x%x, product_code:0x%x\n", i, slaves[i].vendor_id, slaves[i].product_code);
		sc_slave[i] = ecrt_master_slave_config(master, 0, i, slaves[i].vendor_id, slaves[i].product_code);
		if(NULL == sc_slave[i])
		{
			dzlog_error("master get slave config fail vendor_id:0x%x product_code:0x%x\n", slaves[i].vendor_id, slaves[i].product_code);
			return -1;
		}
	}
	 
	return 0;
}

int tgic_ecat_slave_config_pdos(void)
{
	int i = 0;
	int slave_count = 0;
	ec_sync_info_t slave_syncs[5];

	memset(slave_syncs, 0, sizeof(slave_syncs));
	slave_count = ect_get_slave_count();

	for (i = 0; i < slave_count; i++)
	{
		slave_syncs[0].index = 0;
		slave_syncs[0].dir = EC_DIR_OUTPUT;
		slave_syncs[0].n_pdos = 0;
		slave_syncs[0].pdos = NULL;
		slave_syncs[0].watchdog_mode = EC_WD_DISABLE;
		
		slave_syncs[1].index = 1;
		slave_syncs[1].dir = EC_DIR_INPUT;
		slave_syncs[1].n_pdos = 0;
		slave_syncs[1].pdos = NULL;
		slave_syncs[1].watchdog_mode = EC_WD_DISABLE;
		
		slave_syncs[2].index = 2;
		slave_syncs[2].dir = EC_DIR_OUTPUT;
		slave_syncs[2].n_pdos = slaves[i].rxpdo_group_count;
		slave_syncs[2].pdos = slaves[i].rxpdos;
		slave_syncs[2].watchdog_mode = EC_WD_ENABLE;
		
		slave_syncs[3].index = 3;
		slave_syncs[3].dir = EC_DIR_INPUT;
		slave_syncs[3].n_pdos = slaves[i].txpdo_group_count;
		slave_syncs[3].pdos = slaves[i].txpdos;
		slave_syncs[3].watchdog_mode = EC_WD_ENABLE;

		slave_syncs[4].index = (uint8_t)EC_END;
		
	    if (ecrt_slave_config_pdos(sc_slave[i], EC_END, slave_syncs) < 0) 
	    {
	        dzlog_error("Failed to configure slave %d PDOs.\n", i);
	        return -1;
	    }
		
	}
	 
	return 0;
}


int tgic_ecat_domain_reg_pdo_entry_list(void)
{
	int i = 0;
	int idx = 0;
	int slave_count = 0;
	unsigned int off_var1 = 0;
	unsigned int off_var2 = 0;

	ec_pdo_entry_reg_t domain1_regs[MAX_SLAVES*3];
	
	memset(domain1_regs, 0, sizeof(domain1_regs));
	
	slave_count = ect_get_slave_count();
	for (i = 0; i < slave_count; i++)
	{
		domain1_regs[idx].alias = 0;
		domain1_regs[idx].position = i;
		domain1_regs[idx].vendor_id = slaves[i].vendor_id;
		domain1_regs[idx].product_code = slaves[i].product_code;
		domain1_regs[idx].index = slaves[i].rxpdos[0].entries[0].index;
		domain1_regs[idx].subindex = slaves[i].rxpdos[0].entries[0].subindex;
		domain1_regs[idx].offset = &off_var1;
		idx++;

		domain1_regs[idx].alias = 0;
		domain1_regs[idx].position = i;
		domain1_regs[idx].vendor_id = slaves[i].vendor_id;
		domain1_regs[idx].product_code = slaves[i].product_code;
		domain1_regs[idx].index = slaves[i].txpdos[0].entries[0].index;
		domain1_regs[idx].subindex = slaves[i].txpdos[0].entries[0].subindex;
		domain1_regs[idx].offset = &off_var2;
		idx++;
	}
		
	if (ecrt_domain_reg_pdo_entry_list(domain1, domain1_regs) < 0) 
	{
    	dzlog_error("PDO entry registration failed!\n");
    	return -1;
	}

	return 0;
}


int tgic_ecat_slave_config_dc(void)
{
	int i = 0;
	int ret = 0;
	int slave_count = 0;

	slave_count = ect_get_slave_count();
	for (i = 0; i < slave_count; i++) 
	{
		//if (slaves[i].product_code == R_OP0100A)
		{
			//使能DC与sync0
			ret = ecrt_slave_config_dc(sc_slave[i] , 0x0300, PERIOD_NS, PERIOD_NS/4, 0, 0);
			if (ret < 0) 
			{
				dzlog_error("slave %d ecrt_slave_config_dc failed!\n", i);
			}
		}
	}

	//选择参考时钟从站
	ret = ecrt_master_select_reference_clock(master, sc_slave[0]);
	if (ret < 0) 
	{
		dzlog_error("select_reference_clock failed!\n");
    	return -1;
	}
	return 0;
}


int tgic_ecat_master_config_slave_initcmds(void)
{
	int i = 0;
	int j = 0;
	int slave_count = 0;

	slave_count = ect_get_slave_count();
	for (i = 0; i < slave_count; i++) 
	{
		if (slaves[i].product_code == R_CE0200A)
		{
			for (j = 0; j < slaves[i].initcmd_count; j++)
			{
				if(0 != ecrt_slave_config_sdo16(sc_slave[i], slaves[i].initcmds[j].index, slaves[i].initcmds[j].subindex, htons(slaves[i].initcmds[j].data)))
				{
					dzlog_notice("slave %d sdo config fail index:0x%x subindex:0x%x data:0x%x.\n", i, slaves[i].initcmds[j].index, slaves[i].initcmds[j].subindex, htons(slaves[i].initcmds[j].data));
				}
			}
		}
	}

	return 0;
}


void ecat_status_check(void)
{

	while(1)
	{
		if (ecat_master_active)
		{
			check_master_state();
			check_slave_config_states();
		}

		sleep(1);
    }

	return;
}


void cyclic_task(void) 
{
    uint16_t master_state = 0;
    static int64_t last_cycle_start = 0;

	wakeup_time = timespec_add(wakeup_time, cycle_time);
	clock_nanosleep(CLOCK_TO_USE, TIMER_ABSTIME, &wakeup_time, NULL);

#if SYNC_MASTER_TO_REF
    ecrt_master_application_time(master, TIMESPEC2NS(wakeup_time));
#else
	int64_t cycle_start = 0;
	// 获取周期开始时间
    cycle_start = system_time_ns();
    // 计算实际周期时间，并更新周期统计（跳过首次）
    if (last_cycle_start != 0)
    {
        long test_cycle_ns = cycle_start - last_cycle_start;
        update_stats(test_cycle_ns);
    }
    last_cycle_start = cycle_start;
#endif

    ecrt_master_receive(master);
    ecrt_domain_process(domain1);
    check_domain1_state();
	
	master_state = g_master_state.al_states;
	
    //处理过程数据
    if (master_state == EC_AL_STATE_OP) 
    {
    	pthread_mutex_lock(&ecat_process_lock);
    	
     	io_test1ms();
    	io_test1s();
        //PI_ConfigProcessData(&mapping);

        pthread_mutex_unlock(&ecat_process_lock);
    }
  
    ecrt_domain_queue(domain1);

#if SYNC_MASTER_TO_REF
	if (master_state == EC_AL_STATE_OP || master_state == EC_AL_STATE_SAFEOP) 
	{
		//计算时间偏移
		calc_cycle_offset();
		ecrt_master_sync_slave_clocks(master);
	}
#endif

    //发送数据
    ecrt_master_send(master);

#if SYNC_MASTER_TO_REF
	//系统周期漂移补偿
    update_cycle_jitter();
#else
	system_time_base = 0;
#endif

    return;
}


int ECAT_Run(const char *xml_file_path)
{
	int ret = 0;
	struct timespec app_time = {0, 0};
	struct sched_param param = {};

	dzlog_notice("Start................\n");
    bind_to_core(3);

	pthread_mutex_init(&ecat_process_lock, NULL);

    param.sched_priority = sched_get_priority_max(SCHED_FIFO);
    dzlog_notice("Using priority %i.\n", param.sched_priority);
    if (sched_setscheduler(0, SCHED_FIFO, &param) == -1) 
    {
        dzlog_error("sched_setscheduler failed\n");
        return -1;
    }

    ret = EniParsing(xml_file_path);
    if (ret != 0) 
    {
        dzlog_error("EniParsing failed with code %d\n", ret);
        return ret;
    }

    master = ecrt_request_master(0);
    if (!master) 
    {
    	dzlog_error("ecrt_request_master failed.\n");
        return -1;
    }

    dzlog_notice("RT system started with %dus cycle time\n", PERIOD_NS/1000);
    ecrt_master_set_send_interval(master, PERIOD_NS/1000);   //设置1ms发送间隔
    
    domain1 = ecrt_master_create_domain(master);
    if (!domain1 ) 
    {
    	dzlog_error("ecrt_master_create_domain fail\n");
        return -1;
    }

    ret = tgic_ecat_master_slave_scan_module(master);
	if (ret < 0)
	{
		dzlog_error("tgic_ecat_master_slave_scan_module fail\n");
		return -1;
	}

    ret = tgic_ecat_master_slave_config(master);
    if (ret < 0)
    {
		dzlog_error("tgic_ecat_master_slave_config fail\n");
        return -1;
    }

	ret = tgic_ecat_slave_config_pdos();
    if (ret < 0)
    {
		dzlog_error("tgic_ecat_slave_config_pdos fail\n");
        return -1;
    }

    ret = tgic_ecat_domain_reg_pdo_entry_list();
    if (ret < 0)
    {
		dzlog_error("tgic_ecat_domain_reg_pdo_entry_list fail\n");
        return -1;
    }

#if SYNC_MASTER_TO_REF
	ret = tgic_ecat_slave_config_dc();
    if (ret < 0)
    {
		dzlog_error("tgic_ecat_slave_config_dc fail\n");
        return -1;
    }
#endif

    //tgic_read_canopen_test();
    
    dzlog_notice("Activating master...\n");
    if (ecrt_master_activate(master)) 
    {
    	dzlog_error("ecrt_master_activate fail\n");
        return -1;
    }

	clock_gettime(CLOCK_MONOTONIC, &app_time);
    ecrt_master_application_time(master, TIMESPEC2NS(app_time));
    
    dzlog_notice("domain data...\n");
    if (!(domain1_pd = ecrt_domain_data(domain1))) 
    {
    	dzlog_error("ecrt_domain_data fail...\n");
        return -1;
    }

    tgic_ecat_master_config_slave_initcmds();

    //PI_ConfigBuildMapping(&Config, &mapping);

	io_data_init();
    ret = tgic_ecat_process_data_map(domain1);
    if (ret < 0)
    {
		dzlog_error("tgic_ecat_process_data_map fail\n");
        return -1;
    }

    if (mlockall(MCL_CURRENT | MCL_FUTURE) == -1)
    {
        dzlog_warn("Warning: Failed to lock memory: %s\n", strerror(errno));
    }

	clock_gettime(CLOCK_MONOTONIC, &wakeup_time);
	wakeup_time = timespec_add(wakeup_time, cycle_time);
	
	ecat_master_active = 1;
	while (1) 
	{
	   cyclic_task();
	}

	ecat_master_active = 0;
	pthread_mutex_destroy(&ecat_process_lock);
	dzlog_notice("EtherCat master exit..");
    return ret;
}


