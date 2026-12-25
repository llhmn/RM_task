#include "FreeRTOS.h"
#include "usart.h"
#include <stdio.h>
#include "CommandTask.h"
#include "cmsis_os2.h"
#include <string.h>
#include "CRC8_CRC16.h"

extern osMutexId_t printfMutexHandle;

int fputc (int ch,FILE *f){
	if (printfMutexHandle != NULL) osMutexAcquire(printfMutexHandle, osWaitForever);
	HAL_UART_Transmit(&huart1,(uint8_t*)&ch,1,0xffff);
	if (printfMutexHandle != NULL) osMutexRelease(printfMutexHandle);
	return ch;
}

static float bytes_to_float(const uint8_t *p)
{
    float value;
	memcpy(&value,p,sizeof(value));
	return value;
}
int parse_frame(FRAME*frame,MOTOR*motor){
	uint8_t *p=frame->buf;
	if(frame->len !=TOTAL_LEN) return -1;
	if(p[IDX_HEAD]!=HEAD_0||p[IDX_HEAD+1]!=HEAD_1) return -1;
	if(p[IDX_LEN]!=DATA_LEN) return -1;
	if(p[IDX_CMD]!=CMD_MOTOR) return -1;
	if(!verify_CRC16_check_sum(p,TOTAL_LEN-TAIL_LEN)) return -1;
	if(p[IDX_TAIL]!=TAIL_0||p[IDX_TAIL+1]!=TAIL_1) return -1;
	
	motor->speed=bytes_to_float(&p[IDX_DATA +OFF_SPEED]);
	motor->position=bytes_to_float(&p[IDX_DATA +OFF_POSITION]);
	motor->current=bytes_to_float(&p[IDX_DATA +OFF_CURRENT]);	
    return 0;
}
void StartCommandTask(void *argument){
	UART1_Receive_Start();
	FRAME frame;
	MOTOR motormessage;
	receivemsg message;

	for(; ;){
		osMessageQueueGet(CommandQueueHandle,&message,0,osWaitForever);
		if(message.len!=TOTAL_LEN) continue;
		memcpy(frame.buf,message.data,TOTAL_LEN);
		frame.len=message.len;
		if(parse_frame(&frame,&motormessage)!=0) continue;
		printf("%.2f rpm,%.2f degree,%.2f A\r\n",motormessage.speed,motormessage.position,motormessage.current);
	}
}
				
		