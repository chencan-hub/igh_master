#include "EtherCAT.h"
#include "zlog.h"
#include "canopen_config.h"


int tgic_read_canopen_sdo(uint16_t ecat_slave, uint16_t canopen_slave, canopen_sdo_datagram_t *rdatagram)
{
	int ret = 0;
	uint16_t index = 0x3400;
	uint8_t subindex = canopen_slave;
	canopen_sdo_datagram_t read_datagram;

	if (NULL == rdatagram)
	{
		printf("pdatagram NULL\n");
		return -1;
	}

	//通知canopen主站要读的对象字典
	ret = tgic_ecat_master_write_slave_sdo(ecat_slave, index, subindex, (const uint8_t*)rdatagram, 8);
	if (ret < 0)
	{
		printf("ecat master write slave sdo %d 0x%x 0x%x fail\n", ecat_slave, index, subindex);
		return -1;
	}
	
	printf("ecat sdo write success:0x%x 0x%x data:\n", index, subindex);
	hex_debug((uint8_t*)rdatagram, sizeof(canopen_sdo_datagram_t));
	
	sleep(1);
	//读取canopen从站对象字典
	ret = tgic_ecat_master_read_slave_sdo(ecat_slave, index, subindex, (uint8_t*)&read_datagram, 8);
	if (ret < 0)
	{
		printf("ecat master read slave sdo %d 0x%x 0x%x fail\n", ecat_slave, index, subindex);
		return -1;
	}

	printf("ecat sdo read success:0x%x 0x%x data:\n", index, subindex);
	hex_debug((uint8_t*)&read_datagram, sizeof(canopen_sdo_datagram_t));
	return 0;
}


int tgic_write_canopen_sdo(uint16_t ecat_slave, uint16_t canopen_slave, canopen_sdo_datagram_t *wdatagram)
{
	int ret = 0;
	uint16_t index = 0x3400;
	uint8_t subindex = canopen_slave;

	if (NULL == wdatagram)
	{
		printf("pdatagram NULL\n");
		return -1;
	}

	ret = tgic_ecat_master_write_slave_sdo(ecat_slave, index, subindex, (const uint8_t*)wdatagram, 8);
	if (ret < 0)
	{
		printf("ecat master write slave sdo %d 0x%x 0x%x fail\n", ecat_slave, index, subindex);
		return -1;
	}

	printf("ecat sdo write success:0x%x 0x%x data:\n", index, subindex);
	hex_debug((uint8_t*)wdatagram, sizeof(canopen_sdo_datagram_t));

	return 0;
}


void tgic_read_canopen_test(void)
{
	int16_t ret = 0;
	canopen_sdo_datagram_t datagram;

	memset(&datagram, 0, sizeof(datagram));
	datagram.func_code = CANOPEN_WRITE_FUNC;
	datagram.data_len = 1;
	datagram.index = htons(0x1401);
	datagram.subindex = 0x02;
	datagram.data[0] = 0x0B;

	ret = tgic_write_canopen_sdo(3, 1, &datagram);
	if (ret < 0)
	{
		printf("tgic_write_canopen_sdo fail\n");
		return;
	}

	memset(&datagram, 0, sizeof(datagram));
	datagram.func_code = CANOPEN_READ_FUNC;
	datagram.data_len = 1;
	datagram.index = htons(0x1401);
	datagram.subindex = 0x02;

	ret = tgic_read_canopen_sdo(3, 1, &datagram);
	if (ret < 0)
	{
		printf("tgic_read_canopen_sdo fail\n");
		return;
	}
	

	return;
}

