
#include "lib_misc_info.h"
#include "lib_ntp.h"
#include "zlog.h"
#include <net/if.h>       // 包含net/if.h获取IFNAMSIZ


#define MAX_IP_LEN 16
#define MAX_GATEWAY_LEN 16
// 网卡信息结构体
typedef struct {
    char ip[MAX_IP_LEN];
    char netmask[MAX_IP_LEN];
    char gateway[MAX_GATEWAY_LEN];
    char interface[IFNAMSIZ];
} NetworkInfo;
//CPU利用率例程
void cpuinfo_demo_init(void);
void cpuinfo_demo_process(void);
void cpuinfo_demo_destroy(void);
//内存总大小和已使用内存大小例程
void meminfo_demo_process(void);
//Ip配置例程
// void netconfig_demo_init(void);
// void netconfig_demo_process(void);
void read_network_info(const char *ifname,NetworkInfo *info);
//日志例程
int log_demo_init(void);
int log_demo_process(void);
//csv写例程
int csv_demo(void);

void ntp_client_demo(void);