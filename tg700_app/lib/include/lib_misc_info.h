#ifndef __CPU_MEMORY_MISC_INFO_H_
#define __CPU_MEMORY_MISC_INFO_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
//
typedef struct cpu_info_stru    cpu_info_t;
/// @brief  创建一个存放CPU信息的结构体变量
/// @param  无
/// @return 一个存放CPU信息的结构体变量指针
extern cpu_info_t* cpu_info_create(void);
/// @brief 读取CPU统计信息
/// @param pInfo 一个存放CPU信息的结构体变量指针
extern void read_cpu_info(cpu_info_t * pInfo);
/// @brief 计算CPU利用率百分比
/// CPU 利用率计算原理：
/// 通过两次读取 /proc/stat 文件（间隔1秒）
/// 计算总时间差和空闲时间差
/// 使用公式：利用率 = (总时间差 - 空闲时间差) / 总时间差 * 100
/// @param prev 前一个存放CPU信息的结构体变量指针
/// @param curr 后一个存放CPU信息的结构体变量指针
/// @return CPU利用率，百分比
extern double calculate_cpu_usage(const cpu_info_t * prev, const cpu_info_t * curr);
/// @brief 销毁存放CPU信息的结构体变量
/// @param pInfo 一个存放CPU信息的结构体变量指针
extern void cpu_info_destroy(cpu_info_t* pInfo);
//
struct memory_info_s
{
    unsigned long total;
    unsigned long used;
};
/// @brief 读取内存信息
/// @param 无
/// @return 内存信息（总内存和已用内存）
extern struct memory_info_s read_memory_info(void);

//1.提供函数，可在主控程序中使用，获得CPU的IP地址
// 2.提供函数，可在主控程序中使用，修改CPU的IP地址
typedef struct net_config_s
{
    int ipAddr[4];
    int subnetMask[4];
    int gateway[4];
}net_config_t;
//     // 获取当前配置
//     net_config_t  netConfig
//     network_config_get(0， &netConfig);    
//     // 设置新IP (示例: 192.168.1.100)
//     netConfig.ipAddr[0] = 192;
//     netConfig.ipAddr[1] = 168;
//     netConfig.ipAddr[2] = 1;
//     netConfig.ipAddr[3] = 100;    
//     // 设置子网掩码 (示例: 255.255.255.0)
//     netConfig.subnetMask[0] = 255;
//     netConfig.subnetMask[1] = 255;
//     netConfig.subnetMask[2] = 255;
//     netConfig.subnetMask[3] = 0;    
//     // 设置网关 (示例: 192.168.1.1)
//     netConfig.gateway[0] = 192;
//     netConfig.gateway[1] = 168;
//     netConfig.gateway[2] = 1;
//     netConfig.gateway[3] = 1;    
//     // 应用新配置
//     network_config_set(0， &netConfig);

/// @brief  初始化网络配置 需root权限
/// @param  无
extern void network_config_init(void);
/// @brief 获取某个端口的IP地址、掩码、网关地址
/// @param port 端口号序号，用户只对所需网口进行编号， 不对未使用网口进行编号
/// @param pNetCfg 存放IP地址、掩码、网关地址的结构体变量
/// @return 0：成功，1：失败
extern int network_config_get(unsigned char port, net_config_t * pNetCfg);
/// @brief 设置某个端口的IP地址、掩码、网关地址 需root权限
/// @param port 端口号序号，用户只对所需网口进行编号， 不对未使用网口进行编号
/// @param pNetCfg 存放IP地址、掩码、网关地址的结构体变量
/// @return 0：成功，1：失败
extern int network_config_set(unsigned char port, net_config_t * pNetCfg);

/// @brief 判断文件是否存在
/// @param path 文件路径
/// @return false：不存在，true：存在
extern bool file_isexist(const char *path);
//
#ifdef __cplusplus
}
#endif

#endif /* __CPU_MEMORY_MISC_INFO_H_ */

