
#ifndef __NTP_CLIENT_H
#define __NTP_CLIENT_H

#include <time.h>
#include <stdint.h>
#include <stdbool.h>

#define NTP_SERVER_PORT 123
#define NTP_REQ_TMO 3000//ms

/// @brief NTP对时初始化
/// @param  无
/// @return 0：成功，其他：失败
extern int ntp_client_init(void);
/// @brief 打印ntp对时IP地址信息
/// @param  无
extern void print_ntp_ip(void);
/// @brief NTP是否有效
/// @param  无
/// @return true：有效，false：无效
extern bool ntp_client_isSyn(void);
/// @brief 销毁NTP线程
/// @param 无
extern void ntp_client_destory(void);
/// @brief 设置对时IP地址
/// @param set_main_ip  对时IP主地址
/// @param set_backup_ip 对时IP备用地址
/// @param set_sync_time 多长时间对时一次（单位：秒）
/// @param is_sync_ntp  是否进行NTP对时，1：进行对时，其他：不进行对时
extern void ntp_client_set_ntp_server_ip(uint8_t *set_main_ip, uint8_t *set_backup_ip, uint32_t set_sync_time, uint8_t is_sync_ntp);

#endif
