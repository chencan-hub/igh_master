
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#include "modbus.h"
#include "zlog.h"


void* modbus_tcp_master(void* arg) 
{
	uint16_t i = 0;
	uint16_t ret = 0;
	modbus_t *ctx = NULL;
	uint16_t read_regs[10];
	uint16_t write_regs[10];

	ctx = modbus_new_tcp("192.168.1.11", 502);
	if (NULL == ctx)
	{
		dzlog_error("modbus_new_tcp fail:%s.\n", modbus_strerror(errno));
		return NULL;
	}

	modbus_set_response_timeout(ctx, 1, 0);

	while (1)
	{
		if (-1 == modbus_connect(ctx))
		{
			dzlog_debug("modbus tcp master connect fail.\n");
			sleep(1);
			continue;
		}
		
		dzlog_notice("modbus tcp master connect success.\n");
		while (1)
		{
			ret = modbus_read_registers(ctx, 0, 10, read_regs);
			if (ret == -1)
			{
				dzlog_error("modbus_read_registers fail:%s.\n", modbus_strerror(errno));
				continue;
			}

			for (i = 0; i < 10; i++)
			{
				write_regs[i] = read_regs[i] + 1;
			}
			
			ret = modbus_write_registers(ctx, 256, 10, write_regs);
			if (ret == -1)
			{
				dzlog_error("modbus_write_registers fail:%s.\n", modbus_strerror(errno));
			}

			usleep(300);
		}
	}
	
	modbus_close(ctx);
	modbus_free(ctx);
	return NULL;
}



void* modbus_tcp_slave(void* arg) 
{
	int i = 0;
	int recv_len = 0;
	int slave_socket = -1;
	int master_socket = -1;
	modbus_t *ctx = NULL;
	modbus_mapping_t * mb_mapping = NULL;
	uint8_t query[MODBUS_TCP_MAX_ADU_LENGTH];
	
	ctx = modbus_new_tcp("192.168.1.86", 503);
	if (NULL == ctx)
	{
		dzlog_error("modbus_new_tcp fail:%s.\n", modbus_strerror(errno));
		return NULL;
	}

	slave_socket = modbus_tcp_listen(ctx, 1);
	if (slave_socket < 0)
	{
		dzlog_error("modbus_tcp_listen fail:%s.\n", modbus_strerror(errno));
		modbus_free(ctx);
		return NULL;
	}

	mb_mapping = modbus_mapping_new(0, 0, 10, 10);

	dzlog_notice("Modbus slave start, listen 192.168.1.86 . 503\n");

	while (1)
	{	
		master_socket = modbus_tcp_accept(ctx, &slave_socket);
		if (master_socket < 0)
		{
			dzlog_debug("modbus_tcp_accept fail.\n");
			sleep(1);
			continue;
		}
		
		dzlog_notice("modbus tcp slave accept success.\n");
		while (1)
		{
			recv_len = modbus_receive(ctx, query);
			if (-1 == recv_len)
			{
				dzlog_error("modbus_receive fail:%s.\n", modbus_strerror(errno));
				modbus_close(ctx);
				master_socket = -1;
				break;
			}
			
			if (-1 == modbus_reply(ctx, query, recv_len, mb_mapping))
			{
				printf("modbus_reply fail:%s.\n", modbus_strerror(errno));
				modbus_close(ctx);
				master_socket = -1;
				break;
			}

			for (i = 0; i < 10; i++)
			{
				mb_mapping->tab_input_registers[i] = mb_mapping->tab_registers[i] + 1;
				//printf("tab_registers[%d]:%d\n", i, mb_mapping->tab_registers[i]);
			}

			usleep(300);
		}
		
	}

	close(slave_socket);
	modbus_mapping_free(mb_mapping);
	modbus_close(ctx);
	modbus_free(ctx);
    return NULL;
}


