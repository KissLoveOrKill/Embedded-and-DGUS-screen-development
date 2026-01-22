#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "USART5.h"
#include "systick.h"
#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "E53_IA1.h"

uint8_t tx_buffer[] ={ 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 
                       0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 
                       0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 
                       0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                       0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
                       0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
                       0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
                       0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
                       0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F,
                       0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
                       0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF,
                       0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
                       0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
                       0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
                       0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF,
                       0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF };

#define ARRAYNUM(arr_name)     (uint32_t)(sizeof(arr_name)/sizeof(*(arr_name)))
#define USART5_DATA_ADDRESS    ((uint32_t)0x40011404)
uint8_t rx_buffer[ARRAYNUM(tx_buffer)];
volatile ErrStatus transfer_status = ERROR;


uint8_t usart5_rxBuf[50];
uint8_t usart5_txBuf[50];
uint8_t HMI_SEND_BUF[20];


uint8_t usart_rx_sta = 0;				//接收状态标记
uint8_t rxaaok;									//接收帧头状态
uint8_t rxp = 0;										//接收数据缓冲区位置

extern int fv2;
uint8_t usart5_counter = 0;
uint8_t usart5_data;
uint8_t HMI_HANDLEFLAG;


//初始化串口5
void HMIInit(uint32_t baud)
{			
    rcu_periph_clock_enable( RCU_GPIOA );

    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART5);

    /* connect port to USARTx_Tx */
		gpio_af_set(GPIOA, GPIO_AF_8, GPIO_PIN_11);

    /* connect port to USARTx_Rx */
		gpio_af_set(GPIOA, GPIO_AF_8, GPIO_PIN_12);

    /* configure USART Tx as alternate function push-pull */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE,GPIO_PIN_11);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_11);

    /* configure USART Rx as alternate function push-pull */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE,GPIO_PIN_12);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_12);

    /* USART configure */
    usart_deinit(USART5);
    usart_baudrate_set(USART5,baud);
    usart_receive_config(USART5, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART5, USART_TRANSMIT_ENABLE);
    usart_enable(USART5);
}


void diwin_init(uint32_t baud)
{
  HMIInit(baud);		//触摸屏初始化
	nvic_irq_enable(USART5_IRQn, 0, 0);//串口中断使能
	usart5Init(EVAL_COM5, baud);
	usart_interrupt_enable(EVAL_COM5, USART_INTEN_RBNEIE);

}
	
void usart_dma_config(void)
{
    dma_single_data_parameter_struct dma_init_struct;
    /* enable DMA1 */
    rcu_periph_clock_enable(RCU_DMA1);
    /* deinitialize DMA channel7(USART0 tx) */
    dma_deinit(DMA1, DMA_CH7);
    dma_init_struct.direction = DMA_MEMORY_TO_PERIPH;
    dma_init_struct.memory0_addr = (uint32_t)tx_buffer;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.periph_memory_width = DMA_PERIPH_WIDTH_8BIT;
    dma_init_struct.number = ARRAYNUM(tx_buffer);
    dma_init_struct.periph_addr = USART5_DATA_ADDRESS;
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_single_data_mode_init(DMA1, DMA_CH7, dma_init_struct);
    /* configure DMA mode */
    dma_circulation_disable(DMA1, DMA_CH7);
    dma_channel_subperipheral_select(DMA1, DMA_CH7, DMA_SUBPERI5);
    
    dma_deinit(DMA1, DMA_CH2);
    dma_init_struct.direction = DMA_PERIPH_TO_MEMORY;
    dma_init_struct.memory0_addr = (uint32_t)rx_buffer;
    dma_single_data_mode_init(DMA1, DMA_CH2, dma_init_struct);
    /* configure DMA mode */
    dma_circulation_disable(DMA1, DMA_CH2);
    dma_channel_subperipheral_select(DMA1, DMA_CH2, DMA_SUBPERI5);
}





void diwen_init(void) {
	nvic_irq_enable(USART5_IRQn, 0, 0);
	usart5Init(EVAL_COM5, 115200u);
	usart_interrupt_enable(EVAL_COM5, USART_INTEN_RBNEIE);

}



void USART5_IRQHandler(void)
{
    static uint8_t rx_cnt = 0;
    if(RESET != usart_flag_get(USART5, USART_FLAG_RBNE))
    {
        uint8_t data = (uint8_t)usart_data_receive(USART5);
        
        if(rx_cnt == 0 && data != 0x5A) return; // 帧头校验 0x5A
        
        uart5_rx_buffer[rx_cnt++] = data;
        
        if(rx_cnt >= 9) // 接收完一帧
        {
            rx_cnt = 0;
        }
    }
}
//往触摸屏写数据示例 5A A5 05 82 59 00 XX XX 参考说明书P164
void WRITE_Lux(uint16_t addr)
{
		usart5_txBuf[0]=0x5a;
		usart5_txBuf[1]=0xa5;
		usart5_txBuf[2]=0x05;
		usart5_txBuf[3]=0x82;
		usart5_txBuf[4]=0x59;
		usart5_txBuf[5]=0x00;
		usart5_txBuf[6]=(uint8_t)((addr>>8)&0xff);
		usart5_txBuf[7]=(uint8_t)(addr&0xff);
		usart5_send(usart5_txBuf, 9);
}
void WRITE_Tem(uint16_t addr)
{
    usart5_txBuf[0]=0x5a;
    usart5_txBuf[1]=0xa5;
    usart5_txBuf[2]=0x05;
    usart5_txBuf[3]=0x82;
    usart5_txBuf[4]=0x5A;
    usart5_txBuf[5]=0x00;
    usart5_txBuf[6]=(uint8_t)((addr>>8)&0xff);
    usart5_txBuf[7]=(uint8_t)(addr&0xff);
    usart5_send(usart5_txBuf, 9);
}
void WRITE_Hum(uint16_t addr)
{
    usart5_txBuf[0]=0x5a;
    usart5_txBuf[1]=0xa5;
    usart5_txBuf[2]=0x05;
    usart5_txBuf[3]=0x82;
    usart5_txBuf[4]=0x5B;
    usart5_txBuf[5]=0x00;
    usart5_txBuf[6]=(uint8_t)((addr>>8)&0xff);
    usart5_txBuf[7]=(uint8_t)(addr&0xff);
    usart5_send(usart5_txBuf, 9);
}
void usart5_send(const uint8_t *buf, uint8_t len)
{
	uint8_t i = 0;
	while(i < len)
	{
		usart_data_transmit(USART5,buf[i++]);
		while(usart_flag_get(USART5,USART_FLAG_TBE) == RESET){}
		while(RESET == usart_flag_get(USART5,USART_FLAG_TC)){}
	}
}

//画曲线示例 5AA5 0C 82 0310 5AA5 0110 0000 XX XX 参考说明书P196
void sys_writ(uint16_t y)
{
	
		usart5_txBuf[0]=0x5a;
		usart5_txBuf[1]=0xa5;	//帧头5AA5
	
		usart5_txBuf[2]=0x0C; //*数据字节长度
		usart5_txBuf[3]=0x82;	//82为写命令
		usart5_txBuf[4]=0x03; 
		usart5_txBuf[5]=0x10;// 0310启动曲线缓冲区
	
	
		usart5_txBuf[6]=0x5a;
		usart5_txBuf[7]=0xa5;//5AA5启动一次曲线写操作
	
		usart5_txBuf[8]=0x01;
		usart5_txBuf[9]=0x00;//0x0110，*高字节01定义占用通道数为1，低字节00未定义写00
	
		usart5_txBuf[10]=0x00;
		usart5_txBuf[11]=0x01;//*0x0000，*高字节00表示0通道，*低字节01表示1个字长度数据“y”
	
		usart5_txBuf[12]=(uint8_t)((y>>8)&0xff);
		usart5_txBuf[13]=(uint8_t)(y&0xff);//所要显示的数据
	
	
	  usart5_send(usart5_txBuf, 14);

}

void WRITE_Something(uint16_t addr,uint8_t reg)
{
    usart5_txBuf[0]=0x5a;
    usart5_txBuf[1]=0xa5;
    usart5_txBuf[2]=0x05;
    usart5_txBuf[3]=0x82;
    usart5_txBuf[4]=0x59;
    usart5_txBuf[5]=reg;
    usart5_txBuf[6]=(uint8_t)((addr>>8)&0xff);
    usart5_txBuf[7]=(uint8_t)(addr&0xff);
    usart5_send(usart5_txBuf, 9);
}
