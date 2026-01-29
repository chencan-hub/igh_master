#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>

#include "led.h"


#define LED1_CTRL_PATH  "/sys/class/leds/cpu_led1/trigger"
#define LED2_CTRL_PATH  "/sys/class/leds/cpu_led2/trigger"
#define LED3_CTRL_PATH  "/sys/class/leds/cpu_led3/trigger"
#define LED4_CTRL_PATH  "/sys/class/leds/cpu_led4/trigger"
#define LED5_CTRL_PATH  "/sys/class/leds/cpu_led5/trigger"


void led_run_enable(uint8_t enable)
{
	char cmd[128];

	memset(cmd, 0, sizeof(cmd));
	
	if (enable)
	{
		sprintf(cmd, "echo timer > %s", LED1_CTRL_PATH);
	}
	else
	{
		sprintf(cmd, "echo none > %s", LED1_CTRL_PATH);
	}

	system(cmd);

	return;
}


void led_alarm_enable(uint8_t enable)
{
	char cmd[128];

	memset(cmd, 0, sizeof(cmd));
	
	if (enable)
	{
		sprintf(cmd, "echo timer > %s", LED2_CTRL_PATH);
	}
	else
	{
		sprintf(cmd, "echo none > %s", LED2_CTRL_PATH);
	}

	system(cmd);

	return;
}


void led_error_enable(uint8_t enable)
{
	char cmd[128];

	memset(cmd, 0, sizeof(cmd));
	
	if (enable)
	{
		sprintf(cmd, "echo timer > %s", LED3_CTRL_PATH);
	}
	else
	{
		sprintf(cmd, "echo none > %s", LED3_CTRL_PATH);
	}

	system(cmd);

	return;
}



