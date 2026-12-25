#ifndef __COMMANDTASK_H
#define __COMMANDTASK_H

#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include <stdio.h>

#define HEAD_0        0xAA
#define HEAD_1        0x55
#define TAIL_0        0x0D
#define TAIL_1        0x0A
#define CMD_MOTOR     0x01

#define HEAD_LEN      2
#define LEN_LEN       1
#define CMD_LEN       1
#define DATA_LEN      12
#define CRC_LEN       2
#define TAIL_LEN      2
#define TOTAL_LEN     20 

#define IDX_HEAD      0
#define IDX_LEN       3
#define IDX_CMD       2
#define IDX_DATA      4
#define IDX_CRC       16
#define IDX_TAIL      18

#define OFF_SPEED     0
#define OFF_POSITION  4
#define OFF_CURRENT   8


typedef struct{
	float speed;
	float position;
	float current;
}MOTOR;

typedef struct {
    uint8_t  buf[TOTAL_LEN];
    uint16_t len;
}FRAME;

void StartCommandTask(void *argument);
int fputc (int ch,FILE *f);
#endif