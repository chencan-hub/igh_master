#ifndef __LIB_STATUS_LIST_H_
#define __LIB_STATUS_LIST_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
//时间
struct tm_def_t
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;//s + ms * 0.001
    int ms;//millisecond
};
//状态号、激活时间、复归时间结构体
typedef struct{
    int statusCode;
    struct tm_def_t activeTime;
    struct tm_def_t resetTime;
}a_status_code_info;
/// @brief 状态列表初始化
/// @param  无
/// @return 0：成功，其他：失败
extern int status_list_init(void);
/// @brief 获取状态列表程序是否在工作
/// @param  无
/// @return true：在工作， false：不在工作
extern bool status_list_isRunning(void);
/// @brief 销毁状态列表程序
/// @param  
extern void status_list_destory(void);
/// @brief 状态列表添加一条状态
/// @param statusCodeInfo  状态号、激活时间、复归时间
/// @return 0：成功，其他：失败
extern int add_status_item(a_status_code_info statusCodeInfo);
//
#ifdef __cplusplus
}
#endif

#endif /* __LIB_STATUS_LIST_H_ */

