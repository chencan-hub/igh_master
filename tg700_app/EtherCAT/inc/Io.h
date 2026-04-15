#ifndef _IO_H_
#define _IO_H_ 

#define R_CE0200A_MAX_NUM (10)
#define MODULE_NUM_MAX (30)

#define R_CE0200A  (0x00000074)
#define R_CE0200A_DI  (0x00001096)
#define R_CE0200A_DO  (0x00001099)
#define R_CE0200A_AI  (0x000010A1)
#define R_CE0200A_AO  (0x000010AD)
#define R_CE0200A_RTD (0x000010AF)
#define R_CE0200A_RHC (0x00001635)
#define R_CE0200A_RSO (0x00001630)
#define R_CE0200A_RSS (0x000010B4)




#define R_OP0100A  (0x00010001)



#define PT100_3850 		(0b0000)
#define PT1000_3850 	(0b0001)
#define PT100_3920 		(0b0010)
#define PT1000_3920 	(0b0011)
#define PT100_385055 	(0b0100)
#define PT1000_385055 	(0b0101)
#define PT100_3916 		(0b0110)
#define PT1000_3916 	(0b0111)
#define PT100_3902 		(0b1000)
#define PT1000_3902 	(0b1001)
#define PT100_6720 		(0b1011)
#define PT1000_6720 	(0b1100)
#define PT100_6178 		(0b1101)
#define PT1000_6178 	(0b1110)


#define AI_RANGE_MINUS10V_TO_10V  (0b0000)
#define AI_RANGE_MINUS5V_TO_5V  (0b0001)
#define AI_RANGE_0V_TO_10V  	(0b0010)
#define AI_RANGE_0V_TO_5V  		(0b0011)
#define AI_RANGE_0MA_TO_20MA  	(0b0100)
#define AI_RANGE_4MA_TO_20MA  	(0b0101)

#define AO_RANGE_MINUS10V_TO_10V  	(0b0000)
#define AO_RANGE_0V_TO_10V  		(0b0001)  //0-10V，0-20ma

#define ANALOG_MIN (-32000)
#define ANALOG_MAX (32000)


#pragma pack(1)

typedef struct do_object_out_s
{
	uint16_t chan1_value : 1;
	uint16_t chan2_value : 1;
	uint16_t chan3_value : 1;
	uint16_t chan4_value : 1;
	uint16_t chan5_value : 1;
	uint16_t chan6_value : 1;
	uint16_t chan7_value : 1;
	uint16_t chan8_value : 1;
	uint16_t chan9_value : 1;
	uint16_t chan10_value : 1;
	uint16_t chan11_value : 1;
	uint16_t chan12_value : 1;
	uint16_t chan13_value : 1;
	uint16_t chan14_value : 1;
	uint16_t chan15_value : 1;
	uint16_t chan16_value : 1;
}do_object_out_t;


typedef struct di_object_in_s
{
	uint16_t chan1_value : 1;
	uint16_t chan2_value : 1;
	uint16_t chan3_value : 1;
	uint16_t chan4_value : 1;
	uint16_t chan5_value : 1;
	uint16_t chan6_value : 1;
	uint16_t chan7_value : 1;
	uint16_t chan8_value : 1;
	uint16_t chan9_value : 1;
	uint16_t chan10_value : 1;
	uint16_t chan11_value : 1;
	uint16_t chan12_value : 1;
	uint16_t chan13_value : 1;
	uint16_t chan14_value : 1;
	uint16_t chan15_value : 1;
	uint16_t chan16_value : 1;
}di_object_in_t;


typedef struct ai_object_in_s
{
	int16_t chan1_value;
	int16_t chan2_value;
	int16_t chan3_value;
	int16_t chan4_value;
}ai_object_in_t; //8 byte

typedef struct ai_object_out_s
{
	uint8_t filter_config : 4;
	uint8_t rang_config : 4;
	uint8_t res1;
}ai_object_out_t; //2 byte

typedef struct ao_object_out_s
{
	int16_t chan1_value;
	int16_t chan2_value;
	int16_t chan3_value;
	int16_t chan4_value;
	
	uint8_t rang_config : 4;
	uint8_t res1 : 4;
	uint8_t res2;
}ao_object_out_t;


typedef struct rtd_object_in_s
{
	int16_t chan1_value;
	int16_t chan2_value;
	int16_t chan3_value;
	int16_t chan4_value;
}rtd_object_in_t;

typedef struct rtd_object_out_s
{
	uint8_t rtd_type : 4; //热电阻类型
	uint8_t chan1_alarm_enable : 1; //断线报警使能  0 报警  1 不报警
	uint8_t chan2_alarm_enable : 1; //断线报警使能  0 报警  1 不报警
	uint8_t chan3_alarm_enable : 1; //断线报警使能  0 报警  1 不报警
	uint8_t chan4_alarm_enable : 1; //断线报警使能  0 报警  1 不报警
	uint8_t res1;
}rtd_object_out_t; //2 byte


typedef struct rhc_object_in_s
{
	int32_t counter_value;
	int32_t chan1_latch_value;
	uint8_t chan1_a_status : 1;
	uint8_t chan1_b_status : 1;
	uint8_t chan1_c_status : 1;
	uint8_t chan1_extern_latch	: 1;
	uint8_t chan1_overflow : 1;
	uint8_t chan1_underflow : 1;
	uint8_t chan1_set_done : 1;
	uint8_t chan1_latch_c_valid : 1;
	uint8_t chan1_latch_ext_valid : 1;
	uint8_t res1 : 7;

	int32_t chan2_freq;
	uint8_t chan2_input1_status : 1;
	uint8_t chan2_input2_status : 1;
	uint8_t chan2_input3_status : 1;
	uint8_t chan2_input4_status : 1;
	uint8_t res3 : 4;
	uint8_t res4;
}rhc_object_in_t;//20 byte

typedef struct rhc_object_out_s
{
	int32_t chan1_set_value;
	uint8_t config;
	uint8_t chan1_set_value_enable : 1;
	uint8_t chan1_latch_positive : 1;
	uint8_t chan1_latch_negative : 1;
	uint8_t chan1_latch_c : 1;
	uint8_t chan1_crl_cnt : 1;
	uint8_t chan1_crl_flow : 1;
	uint8_t res : 2;
	int32_t chan1_threshold0;
	int32_t chan1_threshold1;
	
	int32_t chan2_freq_dete_time;
	int8_t chan2_config_data;
	int8_t res1;
}rhc_object_out_t; //28 byte


typedef struct rso_object_in_s
{
	uint16_t channel[64];
}rso_object_in_t;//128 byte

typedef struct rso_object_out_s
{
	uint16_t channel[64];
}rso_object_out_t; //128 byte

typedef struct rss_object_in_s
{
	uint32_t ch1_counter_value;  	//编码器单圈脉冲值
	uint32_t ch1_round;				//编码器圈数
	uint32_t ch2_counter_value;
	uint32_t ch2_round;
}rss_object_in_t;

typedef struct rss_object_out_s
{
	uint8_t ch1_single_resol;   //单圈分辨率
	uint8_t res1;
	uint32_t ch1_multi_resol;	//多圈分辨率
	uint8_t ch2_single_resol;
	uint8_t res2;
	uint32_t ch2_multi_resol;
	
	uint8_t ch1_code_type : 1; 	//0:二进制码   1:格雷码
	uint8_t ch1_baud_rate : 2;	//0:125K  1:250K	2:500K  3:1M
	uint8_t res3 : 1;
	uint8_t ch2_code_type : 1;
	uint8_t ch2_baud_rate : 2;
	uint8_t res4 : 1;
	uint8_t res5;
}rss_object_out_t;


#pragma pack()

void io_test1ms(void);
void io_test1s(void);
void io_data_init(void);
int tgic_ecat_map_RCE0200A(uint16_t idx, slave_info_t *slave, uint8_t *process_data);
int tgic_ecat_map_ROP0100A(uint16_t idx, slave_info_t *slave, uint8_t *process_data);


#endif
