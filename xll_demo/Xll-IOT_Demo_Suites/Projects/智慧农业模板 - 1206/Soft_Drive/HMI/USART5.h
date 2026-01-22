#ifndef _USART5_H
#define _USART5_H


#include "gd32f4xx.h"

#include <stdio.h>
#include <string.h>

#define SEND_DATA(P)    {usart_data_transmit(TRANS_COM, P);while(RESET == usart_flag_get(TRANS_COM, USART_FLAG_TBE));}//comSendChar(TRANS_COM, P)
#define TX_8(P1)        SEND_DATA((P1)&0xFF)                // send one byte
#define TX_16(P1)       TX_8((P1)>>8);TX_8(P1)              // send two byte
#define TX_32(P1)       TX_16((P1)>>16);TX_16((P1)&0xFFFF)  // send four byte
#define BEGIN_CMD()     TX_16(FRAME_HRAD)

extern volatile uint8_t uart5_rx_buffer[20];
void HMIInit(uint32_t baud);
void usart_dma_config(void);
void  diwin_init(uint32_t baud);
void READ_HMI(uint16_t addr,uint8_t num);

void usart5_send(const uint8_t *buf, uint8_t len);
void WRITE_SD(void);
void WRITE_Hum(uint16_t message);
void WRITE_Lux(uint16_t message);
void WRITE_Tem(uint16_t message);
void WRITE_Something(uint16_t addr,uint8_t reg);
#endif


