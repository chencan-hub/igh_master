#ifndef __LIB_RECORD_DATA_H_
#define __LIB_RECORD_DATA_H_

#ifdef __cplusplus
extern "C" {
#endif

#define FLOAT_DATA_MAX_SIZE  500     //支持浮点数最大个数
#define UINT8_DATA_MAX_SIZE  500     //支持布尔量最大个数
#define ALL_DATA_MAX_SIZE    (FLOAT_DATA_MAX_SIZE + UINT8_DATA_MAX_SIZE)
#define SINGLE_RECORD_SIZE   2528    // FLOAT_DATA_MAX_SIZE * 4 + UINT8_DATA_MAX_SIZE
#define RECORD_QUEUE_SIZE    150000  //100 * 60s * 25min

#include <stdint.h>
#include <stdbool.h>

struct datetime_t
{
    int year;
    int month;
    int mday;
    int hour;
    int minute;
    int second;
    int millisecond;
};
/// @brief 一个录波数据的结构体
typedef struct{
    struct datetime_t tm;
    float             fData[FLOAT_DATA_MAX_SIZE];
    uint8_t           bData[UINT8_DATA_MAX_SIZE];
}a_wave_record;
/// @brief 录波程序初始化
/// @param 无
/// @return 0：成功，其他：失败
extern int record_wave_init(void);
/// @brief 获取录波程序是否在工作
/// @param  无
/// @return true：在工作， false：不在工作
extern bool record_wave_isRunning(void);
/// @brief 销毁录波程序
/// @param  无
extern void record_wave_destory(void);
/// @brief 添加一条录波数据
/// @param waveData 一条录波数据, 当waveData.tm.year不等于0，将使用用户设置的waveData.tm值，当waveData.tm.year等于0时，自动获取系统时间赋值给waveData.tm，
/// @return 0：成功，其他：失败
extern int add_single_wave(a_wave_record waveData);
/// @brief 保存录波文件
/// @param pointsBeforeEvent 激活录波条件前录波点数
/// @param pointAfterEvent 激活录波条件后录波点数
/// @param filePath 录波文件全路径
/// @return 0：成功，其他：失败
extern int save_wave_file(int pointsBeferEvent, int pointAfterEvent, char* filePath);
/// @brief 获取录波所处状态
/// @param  无
/// @return 录波所处状态
extern uint8_t record_wave_state_get(void);
//
#ifdef __cplusplus
}
#endif

#endif /* __LIB_RECORD_DATA_H_ */

