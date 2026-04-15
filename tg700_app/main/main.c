#include <stddef.h>
#include <stdio.h>              /* This ert_main.c example uses printf/fflush */
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/stat.h>


#include "modbus_app.h"
#include "modbus.h"
#include "EtherCAT.h"
#include "InitPara.h"
#include "CpuInfo.h"
#include "StatusCode.h"
#include "Buffer.h"
#include "led.h"
#include "canopen_master.h"


#define TG700_LOG_PATH  ("/home/tgic/log")
#define TG700_LOG_CFG_PATH  ("/home/tgic/log/zlog.conf")
#define TG700_LOG_NAME  ("/home/tgic/log/TG700_log.txt")

#define PRIORITY 70 
#define UIO_NAME ("/dev/uio0")
int uio_fd = 0;

extern int pthread_setname_np(pthread_t thread, const char* name);


void tgic_debug_to_uart(void)
{
	int fd = -1;
	char uart_name[64] = "/dev/ttyFIQ0";

	fd = open(uart_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		dzlog_error("open %s failed\n", uart_name);
		return;
	}

	if (dup2(fd, STDOUT_FILENO) < 0)
	{
		dzlog_error("dup2 failed\n");
		close(fd);
		return;
	}

	close(fd);
	dzlog_notice("dup2 stdout to uart\n");
	return;
	
}


int tgic_log_init(void)
{
    int rc;
    char cmd[128];
    struct stat st;

	memset(cmd, 0, sizeof(cmd));
    if (stat(TG700_LOG_NAME, &st) == 0)
    {
    	sprintf(cmd, "mv %s %s.%s", TG700_LOG_NAME, TG700_LOG_NAME, "bak");
		system(cmd);
    }

    if (stat(TG700_LOG_PATH, &st) != 0)
    {
		mkdir(TG700_LOG_PATH, 0755);
    }
    
    rc = dzlog_init(TG700_LOG_CFG_PATH, "rule_class");
    if (rc) 
	{
		printf("log %s init failed %d\n", TG700_LOG_CFG_PATH, rc);
		return -1;
	}

	return 0;
}


// Ethercat主站函数
void* ethercat_master(void* arg) 
{
    const char *xml_path ="ecat_master_eni.xml";
    ECAT_Run(xml_path); 

    return (void*)NULL;
}

// Ethercat状态检测线程
void* ethercat_status(void* arg) 
{
    ecat_status_check();

    return (void*)NULL;
}

 
void ProgramInit()
{
    cpuinfo_demo_init();
     //netconfig_demo_init();
    // ntp_client_demo();
    
//    parseInitParaDefXML("./init/InitParaDef.xml");
//     parseStatusCodeXML("./init/StatusCode.xml");
//     xml_write_demo();
    // log_demo_init();
    // log_demo_process();
    recwave_demo_init();
//     statusList_demo_init();
//     cpuinfo_demo_init();
//     netconfig_demo_init();
// //     csv_demo();
//     ntp_client_demo();
}
// 主程序函数
void* main_program(void* arg) {
    struct timespec start, end;
    long elapsed_time;
    // 设置线程为实时优先级
    struct sched_param param;
    param.sched_priority = PRIORITY;

    // 获取当前线程的 ID
    pthread_t thread_id = pthread_self();
    dzlog_info("WtgMainProgram Run\n");
    
    // 设置线程的调度策略为 SCHED_FIFO
    if (pthread_setschedparam(thread_id, SCHED_FIFO, &param) != 0) 
    {
        dzlog_error("pthread_setschedparam failed\n");
        return NULL;
    }
    
    //  ProgramInit();
    while (1) 
    {
        // 记录起始时间
        clock_gettime(CLOCK_MONOTONIC, &start);

        // 处理逻辑
        // 这里可以添加你的主程序逻辑处理

        //csv_demo();
        // cpuinfo_demo_process();
        // meminfo_demo_process();
        //  netconfig_demo_process();

        //parseInitParaDefXML("./init/InitParaDef.xml");
        //parseStatusCodeXML("./init/StatusCode.xml");
        //xml_write_demo();
        //csv_demo();
      
        clock_gettime(CLOCK_MONOTONIC, &end);
        elapsed_time = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_nsec - start.tv_nsec) / 1000000;

        // 调整等待时间以保持20ms的周期
        struct timespec sleep_time;
        sleep_time.tv_sec = 0;
        if (elapsed_time< 20)
        {
            sleep_time.tv_nsec = (20000 - elapsed_time * 1000) * 1000; // 将微秒转为纳秒
            nanosleep(&sleep_time, NULL);
        }

    }

}

// 用户接口函数
void* user_interface(void* arg) {

    //TcpComm();
}
void commandCheckHandler(const char *command, int ret)
{
    if (ret)//非 0 则失败
    {
    	dzlog_error("%s fail!return code is %d\n", command, ret);
    }

}

uint16_t bytes_to_word(uint8_t high_byte, uint8_t low_byte) 
{
    return (uint16_t)((high_byte << 8) | low_byte);
}


void power_down_signal_fun(int sign)
{
	int on = 1;
	int count = 4;


	dzlog_warn("power down start...\n");

	fflush(stdout);
	write(uio_fd, &on, count);

	sleep(1);
	dzlog_warn("power down end...\n");
	system("sync");
	return;
}

static void power_init(void)
{
	int Oflags = 0;
	
	signal(SIGIO, power_down_signal_fun);

	uio_fd = open(UIO_NAME, O_RDWR);
	if(uio_fd < 0)
	{
		dzlog_error("open %s fail\n", UIO_NAME);
		return;
	}

	fcntl(uio_fd, F_SETOWN, getpid());
	Oflags = fcntl(uio_fd, F_GETFL);
	fcntl(uio_fd, F_SETFL, Oflags | FASYNC);
	
	return;
}

int main() 
{
    struct timespec ts;
    struct timespec last_time, current_time;
    pthread_t main_thread, user_thread;
    pthread_t ethercat_thread;
    pthread_t ethercat_status_check;
    pthread_t modbus_master_thread;
    pthread_t modbus_slave_thread;
  

	tgic_log_init();

	//tgic_debug_to_uart();
	
	led_run_enable(0);
	led_error_enable(1);
	led_alarm_enable(1);
	
	power_init();

	// 创建Modbus主站线程
    pthread_create(&modbus_master_thread, NULL, modbus_tcp_master, NULL);
    pthread_setname_np(modbus_master_thread, "modbus_master");
    
    // 创建Modbus从站线程
    pthread_create(&modbus_slave_thread, NULL, modbus_tcp_slave, NULL);
    pthread_setname_np(modbus_slave_thread, "modbus_slave");

    // 创建ethercat主站线程
    pthread_create(&ethercat_thread, NULL, ethercat_master, NULL);
    pthread_setname_np(ethercat_thread, "ecat_master");

	// 创建ethercat状态检测线程
    pthread_create(&ethercat_status_check, NULL, ethercat_status, NULL);
    pthread_setname_np(ethercat_status_check, "ethercat_status");
    
    // 创建主程序线程
    pthread_create(&main_thread, NULL, main_program, NULL);
    pthread_setname_np(main_thread, "main_program");
	
    // 创建用户接口线程
    pthread_create(&user_thread, NULL, user_interface, NULL);
    pthread_setname_np(user_thread, "user");

//    if (canopen_master_init() < 0)
//    {
//		dzlog_error("canopen_master_init fail\n");
 //   }

 	led_error_enable(0);

    // 等待线程结束
    pthread_join(modbus_master_thread, NULL);
    pthread_join(modbus_slave_thread, NULL);
    pthread_join(ethercat_thread, NULL);
    pthread_join(main_thread, NULL);
    pthread_join(user_thread, NULL);

    return 0;
}








