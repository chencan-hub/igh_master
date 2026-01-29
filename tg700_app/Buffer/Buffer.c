#include "Buffer.h"
#include <stdio.h>   
#include <string.h> 
#include <time.h>
a_wave_record a_msg;
uint32_t iLoop = 0;
uint8_t iFileIndex = 0;
char filePath[128];
float ua = 57.74;
void recwave_demo_init(void)
{
    int i;
    record_wave_init();
    for (i = 0; FLOAT_DATA_MAX_SIZE > i; i++)
    {
        a_msg.fData[i] = 155555.555688;
    }
    for (i = 0; UINT8_DATA_MAX_SIZE > i; i++)
    {
        a_msg.bData[i] = 1;
    }
}
 struct timespec ts;
struct tm tm_info;
void recwave_demo_process(void)
{
    a_msg.fData[0] = ua;
    a_msg.fData[1] = ua;
    a_msg.fData[2] = ua;
    a_msg.fData[3] = 100;
    a_msg.fData[4] = 200;
    a_msg.fData[5] = 300;
    a_msg.fData[6] = 400;
    a_msg.fData[7] = 5000;
    if (ua > 10000)
    {
        ua = 0;
    }
    else
    {
        ua += 0.5;
    }
    a_msg.bData[0] = 1;
    a_msg.bData[1] = 1;
    a_msg.bData[2] = 1;
    a_msg.bData[3] = 1;
    a_msg.bData[4] = 1;
    a_msg.bData[5] = 1;
    a_msg.bData[6] = 0;
    a_msg.bData[7] = 0;
    a_msg.bData[8] = 1;
    a_msg.bData[9] = 1;
    a_msg.bData[10] = 1;
    a_msg.bData[11] = 1;
    a_msg.bData[12] = 1;
    a_msg.bData[13] = 1;
    a_msg.bData[14] = 1;
    a_msg.bData[15] = 1;

  // 获取系统时间（纳秒精度）
    clock_gettime(CLOCK_REALTIME, &ts);
    
    // 转换为本地时间结构体
    localtime_r(&ts.tv_sec, &tm_info);
    a_msg.tm.year=tm_info.tm_year + 1900;
    a_msg.tm.month=tm_info.tm_mon + 1;
    a_msg.tm.mday=tm_info.tm_mday;
    a_msg.tm.hour=tm_info.tm_hour;
    a_msg.tm.minute=tm_info.tm_min;
    a_msg.tm.second=tm_info.tm_sec;
    a_msg.tm.millisecond=ts.tv_nsec / 1000000;
    add_single_wave(a_msg);

    if ((++iLoop % 5000) == 1)
    {
        printf("add a new record:%d\r\n", iLoop);
    }
    // 100 * 60s * 10min=60000
    if ((iLoop % 75000) == 60006)
    {
        memset(filePath, 0, sizeof(filePath));
        snprintf(filePath, 128, "/mnt/sdcard/recFile%d.csv", iFileIndex++);
        int status=save_wave_file(60000, 60000, filePath);
        printf("save_wave_file status %d\n", status);
    }
}

