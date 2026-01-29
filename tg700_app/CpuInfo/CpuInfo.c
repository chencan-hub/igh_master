#include "CpuInfo.h"
#include <unistd.h>
#include <string.h>
 #include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <errno.h>
cpu_info_t *prev_cpuinfo = 0, *curr_cpuinfo = 0;
net_config_t netCfg_demo;
void cpuinfo_demo_init(void)
{
    prev_cpuinfo = cpu_info_create();
    curr_cpuinfo = cpu_info_create();
}

void cpuinfo_demo_process(void)
{
    // 第一次读取 CPU 数据
    read_cpu_info(prev_cpuinfo);
    // 等待一段时间（例如1秒）
    sleep(1);
    // 第二次读取 CPU 数据
    read_cpu_info(curr_cpuinfo);
    // 计算并显示 CPU 利用率
    double usage = calculate_cpu_usage(prev_cpuinfo, curr_cpuinfo);
    printf("CPU 利用率: %.2f%%\n", usage);
}

void cpuinfo_demo_destroy(void)
{
    cpu_info_destroy(prev_cpuinfo);
    cpu_info_destroy(curr_cpuinfo);
    printf("销毁cpuinfo变量\n");
}

void meminfo_demo_process(void)
{
    struct memory_info_s mem_info;
    // 读取内存信息
    mem_info = read_memory_info();
    printf("总内存: %lu KB, 已用内存: %lu KB\n", mem_info.total, mem_info.used);
}

// void netconfig_demo_init(void)
// {
//     network_config_init();
//     printf("-----------------------1-----------------------\n");
//     network_config_get(0, &netCfg_demo);
//     printf("ipaddress: %d.%d.%d.%d\n",netCfg_demo.ipAddr[0], netCfg_demo.ipAddr[1], netCfg_demo.ipAddr[2], netCfg_demo.ipAddr[3]);
//     printf("submask: %d.%d.%d.%d\n", netCfg_demo.subnetMask[0], netCfg_demo.subnetMask[1], netCfg_demo.subnetMask[2], netCfg_demo.subnetMask[3]);
//     printf("gateway: %d.%d.%d.%d\n", netCfg_demo.gateway[0], netCfg_demo.gateway[1], netCfg_demo.gateway[2], netCfg_demo.gateway[3]);
//     printf("----------------------2------------------------\n");
// }

// void netconfig_demo_process(void)
// {
//     netCfg_demo.ipAddr[0] = 192;
//     netCfg_demo.ipAddr[1] = 168;
//     netCfg_demo.ipAddr[2] = 3;
//     netCfg_demo.ipAddr[3] = 200;
//     netCfg_demo.subnetMask[0] = 255;
//     netCfg_demo.subnetMask[1] = 255;
//     netCfg_demo.subnetMask[2] = 255;
//     netCfg_demo.subnetMask[3] = 0;
//     netCfg_demo.gateway[0] = 192;
//     netCfg_demo.gateway[1] = 168;
//     netCfg_demo.gateway[2] = 3;
//     netCfg_demo.gateway[3] = 254;
//     network_config_set(0, &netCfg_demo);
//     printf("ipaddress: %d.%d.%d.%d\n",netCfg_demo.ipAddr[0], netCfg_demo.ipAddr[1], netCfg_demo.ipAddr[2], netCfg_demo.ipAddr[3]);
//     printf("submask: %d.%d.%d.%d\n", netCfg_demo.subnetMask[0], netCfg_demo.subnetMask[1], netCfg_demo.subnetMask[2], netCfg_demo.subnetMask[3]);
//     printf("gateway: %d.%d.%d.%d\n", netCfg_demo.gateway[0], netCfg_demo.gateway[1], netCfg_demo.gateway[2], netCfg_demo.gateway[3]);
// }

// //对时例程
// void ntp_client_demo(void)
// {
//     uint8_t set_main_ip[4];
//     uint8_t set_backup_ip[4];
//     ntp_client_init();
//     set_main_ip[0] = 192;
//     set_main_ip[1] = 168;
//     set_main_ip[2] = 2;
//     set_main_ip[3] = 111;
//     set_backup_ip[0] = 210;
//     set_backup_ip[1] = 72;
//     set_backup_ip[2] = 145;
//     set_backup_ip[3] = 44;
//     ntp_client_set_ntp_server_ip(set_main_ip, set_backup_ip, 5, 1);
// }


int log_demo_init(void)
{
    int rc;
    rc = dzlog_init("./config/zlog.conf", "rule_class");
    if (rc) 
	{
		printf("init failed\n");
		return -1;
	}
    //打印等级数值越低，等级越高
 	dzlog_debug("debug"); 			//5
	dzlog_info("info,  %d %s", 100, "hello zlog"); //4
	dzlog_notice("notice");			//3
	dzlog_warn("warn"); 			//2
	dzlog_error("error");			//1
	dzlog_fatal("fatal");			//0
#if 0
    rc = zlog_init("./config/zlog.conf", dzlog_init);
    if (rc)
    {
        printf("init failed\n");
        return -1;
    }

    category_demo = zlog_get_category("my_cat");
    if (!category_demo)
    {
        printf("get category fail\n");
        zlog_fini();
        return -1;
    }

    zlog_debug(category_demo, "hello, zlog");
    zlog_info(category_demo, "hello, zlog");
    zlog_notice(category_demo, "hello, zlog");
    zlog_warn(category_demo, "hello, zlog");
    zlog_error(category_demo, "hello, zlog");
    zlog_fatal(category_demo, "hello, zlog");
#endif
    return 0;
}

int log_demo_process(void)
{
    // zlog_debug(category_demo, "hello, zlog!");
    // zlog_info(category_demo, "hello, zlog!");
    // zlog_notice(category_demo, "hello, zlog!");
    // zlog_warn(category_demo, "hello, zlog!");
    // zlog_error(category_demo, "hello, zlog!");
    // zlog_fatal(category_demo, "hello, zlog!");
    dzlog_debug("debug"); 			//5
	dzlog_info("info,  %d %s", 100, "hello zlog"); //4
	dzlog_notice("notice");			//3
	dzlog_warn("warn"); 			//2
	dzlog_error("error");			//1
	dzlog_fatal("fatal");			//0
    return 0;
}

//读取网卡信息
// 读取IP地址
int get_interface_ip(const char *ifname, char *ip_buffer) {
    int fd;
    struct ifreq ifr;
    
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return -1;
    }

    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    ifr.ifr_name[IFNAMSIZ - 1] = '\0';

    if (ioctl(fd, SIOCGIFADDR, &ifr) == -1) {
        perror("ioctl SIOCGIFADDR");
        close(fd);
        return -1;
    }

    struct sockaddr_in *ip_addr = (struct sockaddr_in *)&ifr.ifr_addr;
    strncpy(ip_buffer, inet_ntoa(ip_addr->sin_addr), MAX_IP_LEN - 1);
    ip_buffer[MAX_IP_LEN - 1] = '\0';

    close(fd);
    return 0;
}

// 读取子网掩码
int get_interface_netmask(const char *ifname, char *netmask_buffer) {
    int fd;
    struct ifreq ifr;
    
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return -1;
    }

    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    ifr.ifr_name[IFNAMSIZ - 1] = '\0';

    if (ioctl(fd, SIOCGIFNETMASK, &ifr) == -1) {
        perror("ioctl SIOCGIFNETMASK");
        close(fd);
        return -1;
    }

    struct sockaddr_in *netmask_addr = (struct sockaddr_in *)&ifr.ifr_netmask;
    strncpy(netmask_buffer, inet_ntoa(netmask_addr->sin_addr), MAX_IP_LEN - 1);
    netmask_buffer[MAX_IP_LEN - 1] = '\0';

    close(fd);
    return 0;
}

// 读取网关（需要读取路由表）
int get_interface_gateway(const char *ifname, char *gateway_buffer) {
    FILE *fp;
    char line[256];
    char *token;
    char current_iface[IFNAMSIZ];
    
    fp = fopen("/proc/net/route", "r");
    if (fp == NULL) {
        perror("fopen /proc/net/route");
        return -1;
    }

    // 跳过第一行标题
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        // 解析路由表行
        token = strtok(line, " \t");
        if (token == NULL) continue;
        
        strncpy(current_iface, token, IFNAMSIZ - 1);
        current_iface[IFNAMSIZ - 1] = '\0';

        // 检查接口名称是否匹配
        if (strcmp(current_iface, ifname) != 0) {
            continue;
        }

        // 获取目标地址
        token = strtok(NULL, " \t");
        // 获取网关地址
        token = strtok(NULL, " \t");
        
        if (token != NULL && strcmp(token, "00000000") == 0) {
            // 默认网关
            token = strtok(NULL, " \t");
            if (token != NULL) {
                unsigned int gw_addr;
                sscanf(token, "%x", &gw_addr);
                struct in_addr addr;
                addr.s_addr = gw_addr;
                strncpy(gateway_buffer, inet_ntoa(addr), MAX_GATEWAY_LEN - 1);
                gateway_buffer[MAX_GATEWAY_LEN - 1] = '\0';
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);
    return -1; // 未找到网关
}

// 读取完整的网卡信息
int get_network_info(const char *ifname, NetworkInfo *info) {
    int ret = 0;
    
    strncpy(info->interface, ifname, IFNAMSIZ - 1);
    info->interface[IFNAMSIZ - 1] = '\0';

    if (get_interface_ip(ifname, info->ip) != 0) {
        strcpy(info->ip, "N/A");
        ret = -1;
    }

    if (get_interface_netmask(ifname, info->netmask) != 0) {
        strcpy(info->netmask, "N/A");
        ret = -1;
    }

    if (get_interface_gateway(ifname, info->gateway) != 0) {
        strcpy(info->gateway, "N/A");
        ret = -1;
    }

    return ret;
}
void read_network_info(const char *ifname,NetworkInfo *info) {
   // printf("=== Current Network Configuration ===\n");
    if (get_network_info(ifname, info) == 0) {
         printf("Current Network Configuration Sucess\n");
        // printf("Interface: %s\n", info->interface);
        // printf("IP Address: %s\n", info->ip);
        // printf("Netmask: %s\n", info->netmask);
        // printf("Gateway: %s\n", info->gateway);
        // printf("----------------------------------------\n");
    } else {
        printf("Failed to get network info for %s\n", ifname);
    }
    
}
// 写csv文件的示例
size_t csv_write_file(FILE *fp, void *data, size_t size)
{
    size_t count = 0;
    char *data_p = data;
    for (size_t i = 0; i < size; i++)
    {
        if (fputc(data_p[i], fp) == EOF)
        {
            return count;
        }
        ++count;
    }
    return count;
}

struct UIData
{
    float ua;
    float ub;
    float uc;
    int ia;
    int ib;
    int ic;
};

int csv_demo(void)
{
    const char file_path[128] = "csv_file.csv";
    char buf[200];
    struct UIData ui_data;
    FILE *fp = fopen(file_path, "ab");
    ui_data.ua = 1.1;
    ui_data.ub = 0;
    ui_data.uc = 0;
    ui_data.ia = 0;
    ui_data.ib = 0;
    ui_data.ic = 0;
    size_t len = sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    ui_data.ua = 1.1;
    ui_data.ub = 2.2;
    ui_data.uc = 0;
    ui_data.ia = 0;
    ui_data.ib = 0;
    ui_data.ic = 0;
    sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    ui_data.ua = 1.1;
    ui_data.ub = 2.2;
    ui_data.uc = 3.3;
    ui_data.ia = 0;
    ui_data.ib = 0;
    ui_data.ic = 0;
    sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    ui_data.ua = 1.1;
    ui_data.ub = 2.2;
    ui_data.uc = 3.3;
    ui_data.ia = 4;
    ui_data.ib = 0;
    ui_data.ic = 0;
    sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    ui_data.ua = 1.1;
    ui_data.ub = 2.2;
    ui_data.uc = 3.3;
    ui_data.ia = 4;
    ui_data.ib = 5;
    ui_data.ic = 0;
    sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    ui_data.ua = 1.1;
    ui_data.ub = 2.2;
    ui_data.uc = 3.3;
    ui_data.ia = 4;
    ui_data.ib = 5;
    ui_data.ic = 6;
    sprintf(buf, "%f,%f,%f,%d,%d,%d\n", ui_data.ua, ui_data.ub, ui_data.uc, ui_data.ia, ui_data.ib, ui_data.ic);
    csv_write_file(fp, buf, len);
    fclose(fp);
    return 0;
}