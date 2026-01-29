#include "EtherCAT.h"
#include "Io.h"
#include "ecrt.h"
#include "zlog.h"


do_object_out_t *do_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};
di_object_in_t *di_in_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};

ai_object_in_t *ai_in_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};
ai_object_out_t *ai_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};

ao_object_out_t *ao_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};

rtd_object_in_t *rtd_in_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};
rtd_object_out_t *rtd_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};

rhc_object_in_t *rhc_in_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};
rhc_object_out_t *rhc_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};

rso_object_in_t *rso_in_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};
rso_object_out_t *rso_out_obj[R_CE0200A_MAX_NUM][MODULE_NUM_MAX] = {NULL};


uint16_t *canopen_out[MAX_SLAVES] = {NULL};
uint16_t *canopen_in[MAX_SLAVES] = {NULL};


int tgic_ecat_map_RCE0200A(uint16_t idx, slave_info_t *slave, uint8_t *process_data)
{
	int i = 0;
	uint16_t out_data_offset = 0;
	uint16_t in_data_offset = 0;
	uint16_t di_count = 0;
	uint16_t do_count = 0;
	uint16_t ai_count = 0;
	uint16_t ao_count = 0;
	uint16_t rtd_count = 0;
	uint16_t rhc_count = 0;
	uint16_t rso_count = 0;
	uint16_t module_type = 0;
	uint8_t *out_process_data = NULL;
	uint8_t *in_process_data = NULL;
	
	if (!slave || !process_data)
	{
		dzlog_error("in param fail\n");
		return -1;
	}

	if(idx >= R_CE0200A_MAX_NUM)
	{
		dzlog_error("idx %d error\n", idx);
		return -1;
	}

	out_process_data = process_data;
	in_process_data = (process_data + slave->output_bytes);
	
	in_data_offset += 2;//耦合器本身有2字节输入
	for (i = 0; i < slave->initcmd_count; i++)
	{	
		dzlog_info("out_data_offset:%d, in_data_offset:%d\n", out_data_offset, in_data_offset);
		module_type = htons(slave->initcmds[i].data);
		switch (module_type)
		{
			case R_CE0200A_DI:
			{
				dzlog_info("R_CE0200A_DI out_data_len:%d, in_data_len:%d\n", 0, sizeof(di_object_in_t));
				dzlog_info("idx:%d, di_count:%d\n", idx, di_count);
				di_in_obj[idx][di_count] = (di_object_in_t*)(in_process_data + in_data_offset);
				in_data_offset += sizeof(di_object_in_t);
				di_count++;
				break;
			}
			case R_CE0200A_DO:
			{
				dzlog_info("R_CE0200A_DO out_data_len:%d, in_data_len:%d\n", sizeof(do_object_out_t), 0);
				dzlog_info("idx:%d, do_count:%d\n", idx, do_count);
				do_out_obj[idx][do_count] = (do_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(do_object_out_t);
				do_count++;
				break;
			}
			case R_CE0200A_AI:
			{
				dzlog_info("R_CE0200A_AI out_data_len:%d, in_data_len:%d\n", sizeof(ai_object_out_t), sizeof(ai_object_in_t));
				dzlog_info("idx:%d, ai_count:%d\n", idx, ai_count);
				ai_in_obj[idx][ai_count] = (ai_object_in_t*)(in_process_data + in_data_offset);
				in_data_offset += sizeof(ai_object_in_t);

				ai_out_obj[idx][ai_count] = (ai_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(ai_object_out_t);
				ai_count++;
				break;
			}
			case R_CE0200A_AO:
			{
				dzlog_info("R_CE0200A_AO out_data_len:%d, in_data_len:%d\n", sizeof(ao_object_out_t), 0);
				dzlog_info("idx:%d, ao_count:%d\n", idx, ao_count);
				ao_out_obj[idx][ao_count] = (ao_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(ao_object_out_t);
				ao_count++;
				break;
			}
			case R_CE0200A_RTD:
			{
				dzlog_info("R_CE0200A_RTD out_data_len:%d, in_data_len:%d\n", sizeof(rtd_object_out_t), sizeof(rtd_object_in_t));
				dzlog_info("idx:%d, rtd_count:%d\n", idx, rtd_count);
				rtd_in_obj[idx][rtd_count] = (rtd_object_in_t*)(in_process_data + in_data_offset);
				in_data_offset += sizeof(rtd_object_in_t);

				rtd_out_obj[idx][rtd_count] = (rtd_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(rtd_object_out_t);
				rtd_count++;
				break;
			}
			case R_CE0200A_RHC:
			{
				dzlog_info("R_CE0200A_RHC out_data_len:%d, in_data_len:%d\n", sizeof(rhc_object_out_t), sizeof(rhc_object_in_t));
				dzlog_info("idx:%d, rhc_count:%d\n", idx, rhc_count);
				rhc_in_obj[idx][rhc_count] = (rhc_object_in_t*)(in_process_data + in_data_offset);
				in_data_offset += sizeof(rhc_object_in_t);

				rhc_out_obj[idx][rhc_count] = (rhc_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(rhc_object_out_t);
				rhc_count++;
				break;
			}
			case R_CE0200A_RSO:
			{
				dzlog_info("R_CE0200A_RSO out_data_len:%d, in_data_len:%d\n", sizeof(rso_object_out_t), sizeof(rso_object_in_t));
				dzlog_info("idx:%d, rso_count:%d\n", idx, rso_count);
				rso_in_obj[idx][rso_count] = (rso_object_in_t*)(in_process_data + in_data_offset);
				in_data_offset += sizeof(rso_object_in_t);

				rso_out_obj[idx][rso_count] = (rso_object_out_t*)(out_process_data + out_data_offset);
				out_data_offset += sizeof(rso_object_out_t);
				rso_count++;
				break;
			}
			default:
			{
				dzlog_error("module_type:0x%x no find\n", slave->module_type);
				break;
			}
		}
	}

	dzlog_info("all_out_data_len:%d  all_in_data_len:%d\n", out_data_offset, in_data_offset);
	
	return 0;
}

int tgic_ecat_map_ROP0100A(uint16_t idx, slave_info_t *slave, uint8_t *process_data)
{
	uint8_t *out_process_data = NULL;
	uint8_t *in_process_data = NULL;
	
	if (!slave || !process_data)
	{
		dzlog_error("in param fail\n");
		return -1;
	}


	if(idx >= MAX_SLAVES)
	{
		dzlog_error("idx %d error\n", idx);
		return -1;
	}

	out_process_data = process_data;
	in_process_data = (process_data + slave->output_bytes);
	
	canopen_out[idx] = (uint16_t*)out_process_data;
	canopen_in[idx] = (uint16_t*)in_process_data;
	return 0;
}


void tgic_do_test(void)
{
	int i = 0;
	int j = 0;
	static uint16_t do_dir = 0;

	for(i = 0; i < R_CE0200A_MAX_NUM; i++)
	{	
		for(j = 0; j < MODULE_NUM_MAX; j++)
		{
			do_object_out_t *ao_out = do_out_obj[i][j];
			if (NULL == ao_out)
			{
				continue;
			}

			//printf("i:%d,j:%d\n", i, j);
			if (do_dir)
			{
				*(uint16_t*)ao_out = 0xFFFF;
			}
			else
			{
				*(uint16_t*)ao_out = 0x0000;
			}
		}
	}

	if (do_dir)
	{
		do_dir = 0;
	}
	else
	{
		do_dir = 1;
	}
	
	return;
}

void tgic_di_test(void)
{
	static uint16_t do_dir = 0;
	di_object_in_t *di0_in = di_in_obj[0][0];

	if (NULL == di0_in)
	{
		return;
	}
	
	if (*(uint16_t*)di0_in != 0)
	{
		//printf("di data:0x%x\n", *(uint16_t*)di0_in);
	}

	return;
}

void tgic_ao_test(void)
{
	float ai_value = 0.0;
	ao_object_out_t *ao0_out = ao_out_obj[0][0];

	if (NULL == ao0_out)
	{
		return;
	}
	
	ao0_out->rang_config = AO_RANGE_0V_TO_10V;
	ao0_out->chan1_value = 10 * ANALOG_MAX / 20;
	
	return;
}


void tgic_ai_test(void)
{
	float ai_value = 0.0;
	ai_object_in_t *ai0_in = ai_in_obj[0][0];
	ai_object_out_t *ai0_out = ai_out_obj[0][0];

	if (NULL == ai0_in || NULL == ai0_out)
	{
		return;
	}
	
	ai0_out->rang_config = AI_RANGE_0MA_TO_20MA;
	switch (ai0_out->rang_config)
	{
		case AI_RANGE_MINUS10V_TO_10V:
		{
			break;
		}
		case AI_RANGE_MINUS5V_TO_5V:
		{
			break;
		}
		case AI_RANGE_0V_TO_10V:
		{
			ai_value = 10.0 * ai0_in->chan1_value / (float)ANALOG_MAX;
			//printf("AI chan1_value:%d\n", ai0_in->chan1_value);
			//printf("AI chan1:%.5fV\n", ai_value);
			break;
		}
		case AI_RANGE_0V_TO_5V:
		{
			break;
		}
		case AI_RANGE_0MA_TO_20MA:
		{
			ai_value = 20.0 * ai0_in->chan1_value / (float)ANALOG_MAX;
			//printf("AI chan1_value:%d\n", ai0_in->chan1_value);
			//printf("AI chan1:%.5fma\n", ai_value);
			break;
		}
		case AI_RANGE_4MA_TO_20MA:
		{
			break;
		}
		default:
		{
			dzlog_error("rang_config:0x%x no find\n", ai0_out->rang_config);
			break;
		}
	}
	
	return;
}

void tgic_rtd_test(void)
{
	static int16_t rtd_value_old = 0;
	rtd_object_in_t *rtd0_in = rtd_in_obj[0][0];
	rtd_object_out_t *rtd0_out = rtd_out_obj[0][0];
	
	if (NULL == rtd0_in || NULL == rtd0_out)
	{
		return;
	}
	
	rtd0_out->rtd_type = PT100_3850;
	rtd0_out->chan1_alarm_enable = 1;
	rtd0_out->chan2_alarm_enable = 1;
	rtd0_out->chan3_alarm_enable = 1;
	rtd0_out->chan4_alarm_enable = 1;
	
	if (rtd0_in->chan1_value != rtd_value_old)
	{
		//printf("RTD chan1_value:%d\n", rtd0_in->chan1_value);
		rtd_value_old = rtd0_in->chan1_value;
	}
	return;
}

void tgic_rhc_test(void)
{
	rhc_object_in_t *rhc_in = rhc_in_obj[0][0];
	rhc_object_out_t *rhc_out = rhc_out_obj[0][0];
	
	if (NULL == rhc_in || NULL == rhc_out)
	{
		return;
	}

	rhc_out->chan2_freq_dete_time = 10000;

	if (rhc_in->chan2_freq != 0)
	{
		dzlog_info("chan2_freq:%d\n", rhc_in->chan2_freq);
		dzlog_info("chan2_input1_status:%d\n", rhc_in->chan2_input1_status);
	}
	
	return;
}


void tgic_rso_test(void)
{
	rso_object_in_t *rso_in =  rso_in_obj[0][0];
	rso_object_out_t *rso_out =  rso_out_obj[0][0];

	if (NULL == rso_in || NULL == rso_out)
	{
		return;
	}

	rso_out->channel[0] = 0x01;
	rso_out->channel[1] = 0x02;
	rso_out->channel[2] = 0x03;
	rso_out->channel[3] = 0x04;
	rso_out->channel[4] = 0x05;

	//printf("rso in chan0:%d\n", rso_in->channel[0]);
	//printf("rso in chan1:%d\n", rso_in->channel[1]);
	//printf("rso in chan2:%d\n", rso_in->channel[2]);
	//printf("rso in chan3:%d\n", rso_in->channel[3]);
	//printf("rso in chan4:%d\n", rso_in->channel[4]);
	
	return;
}


void tgic_canopen_test(void)
{
	uint16_t * canopen_out0 = canopen_out[0];
	uint16_t * canopen_in0 = canopen_in[0];
	
	if (NULL == canopen_out0 || NULL == canopen_in0)
	{
		return;
	}

	for (int i = 0; i < 5; i++)
	{
		//canopen_out0[i] = i + 1;
	}
	canopen_out0[0] = 0x1122;
	canopen_out0[1] = 0x3344;
	canopen_out0[2] = 0x5566;
	canopen_out0[3] = 0x7788;
	
	

	printf("=================================\n");
	printf("canopen_in1:0x%x\n", canopen_in0[0]);
	printf("canopen_in2:0x%x\n", canopen_in0[1]);
	printf("canopen_in3:0x%x\n", canopen_in0[2]);
	printf("canopen_in4:0x%x\n", canopen_in0[3]);
	printf("canopen_in5:0x%x\n", canopen_in0[4]);
	printf("canopen_in16:0x%x\n", canopen_in0[15]);

	return;
}



/* 执行周期1ms */
void io_test1ms(void)
{
	usleep(200);
	return;
}


/* 执行周期1s */
void io_test1s(void)
{
	static uint16_t count = 0;

	if(count <= 500)
	{
		count++;
		return;
	}
	count = 0;

	//printf("-----------------------------------------------\n");

	tgic_do_test();
	tgic_di_test();
	tgic_ao_test();
	tgic_ai_test();
	tgic_rtd_test();
	tgic_rhc_test();
	tgic_rso_test();
	//tgic_canopen_test();

	//hex_debug_process_data();
	return;
	
}


void io_data_init(void)
{
	memset(do_out_obj, 0, sizeof(do_out_obj));
	memset(di_in_obj, 0, sizeof(di_in_obj));
	memset(ai_in_obj, 0, sizeof(ai_in_obj));
	memset(ai_out_obj, 0, sizeof(ai_out_obj));
	memset(ao_out_obj, 0, sizeof(ao_out_obj));
	memset(rtd_in_obj, 0, sizeof(rtd_in_obj));
	memset(rtd_out_obj, 0, sizeof(rtd_out_obj));
	memset(rhc_in_obj, 0, sizeof(rhc_in_obj));
	memset(rtd_out_obj, 0, sizeof(rtd_out_obj));
	memset(canopen_out, 0, sizeof(canopen_out));
	memset(canopen_in, 0, sizeof(canopen_in));
	return;
}
