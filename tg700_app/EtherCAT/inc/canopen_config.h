#ifndef _CANOPEN_CONFIG_H_
#define _CANOPEN_CONFIG_H_ 

#pragma pack(1)

#define CANOPEN_WRITE_FUNC 	0x01
#define CANOPEN_READ_FUNC 	0x02



typedef struct canopen_sdo_datagram_s
{
	uint8_t func_code : 2;	//功能码 1:写 2:读
	uint8_t data_len : 3;	//操作数据长度,最大4字节
	uint8_t res1 : 3;
	uint16_t index;			//索引
	uint8_t subindex;		//子索引
	uint8_t data[4];		//数据
} canopen_sdo_datagram_t; //8字节


#pragma pack()

void tgic_read_canopen_test(void);

#endif
