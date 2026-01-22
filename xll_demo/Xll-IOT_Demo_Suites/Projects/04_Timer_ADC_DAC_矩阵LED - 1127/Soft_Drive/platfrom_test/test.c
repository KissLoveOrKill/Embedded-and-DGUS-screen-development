#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "diwen.h"
#include "74HC595_LED.h"
#include "timer.h"
#include "systick.h"
#include "test.h"
#include <stdio.h>
#include <stdlib.h>
#include "user.h"
#include "DAC.h"
#include "ADC.h"
#include "oled.h"
/*
00010000
11111110
10010010
10010010
11111110
10010010
00010000
00010000  //ʾ�����С���
*/
// ��ʱ��д�ֱ�������
uint8_t row[]      = {0x3e,0x12,0x12,0xff,0x12,0x12,0x3e,0x00};					//����
uint8_t core[]     = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f}; 

uint8_t row_clear[]= {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};		      //8*8LED����
uint8_t cal_clear[]= {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};

uint8_t row1[]     = {0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10};
uint8_t core1[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};	
			  /*���ֵ�һ�ʻ�*/
uint8_t row2[]     = {0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x2};
uint8_t core2[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f}; 
				/*���ֵڶ��ʻ�*/
uint8_t row3[]     = {0x83,0x93,0x93,0x93,0x93,0x93,0x83,0x3};
uint8_t core3[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f}; 
				/*���ֵ����ʻ�*/
uint8_t row4[]     = {0xFF,0x8E,0xF2,0x82,0xFA,0x8A,0xFF,0x81};
uint8_t core4[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
/*���ֵ��ıʻ�*/

uint8_t row5[]     = {0x83,0x93,0x9F,0xF3,0x93,0x9F,0x83,0x3};
uint8_t core5[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};

uint8_t row6[]     = {0x23,0x26,0x28,0xE0,0x68,0x2C,0x26,0x20};
uint8_t core6[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};

uint8_t row7[]     = {0x10,0x10,0xFE,0x91,0x21,0x21,0x21,0x22};
uint8_t core7[]    = {0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};

uint8_t select[]={0x01,0x02,0x04,0x08};//λѡ
uint8_t code_table[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e,
											0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10}; //0-9,A-F,��С�����0-9
uint8_t i;
volatile uint16_t tim3_count = 0;

uint8_t uart5_rx_buffer[20];
uint8_t uart5_send_buffer[100];
uint8_t uart5_rx_len=0;
uint8_t uart5_recv_end_flag=0;

uint8_t HMI_SEND_BUF[20] = {0};
uint8_t usart1_counter = 0;
uint8_t usart1_data;
uint8_t usart1_rxBuf[50];
uint8_t usart1_txBuf[50];
uint8_t HMI_HANDLEFLAG;

uint8_t LED_FLAG[5] = {0};
uint8_t HMI_FLAG[6] = {0};
uint8_t TEMP = 25;//�ϵ��¶�
uint8_t VOLUME = 50;//�ϵ�����
uint16_t PLAY = 0;//
uint8_t PLAY_N = 0;
uint8_t UP_POWER_FLAG=0;
uint16_t datareceive=0;
const uint16_t ReceiveData[8];
static uint8_t uart5_rcev_index = 0;

//ADC\DAC��������

char arr[5]={0};
uint16_t dac_value;
float dac_output_value = 0.0;
float adc_output_value = 0.000;
int adc_value = 0;
float adc_real_value = 0.0;
uint8_t dac_mode_select = 0;
 uint16_t  DAC_OUT_VAL1=0x0000;
 uint16_t  DAC_OUT_VAL=0x0000;
float dac_value1 = 0.000; 

char adc_value_play[5];
int code_error=0;
//ϵͳ��ʼ��
void system_init(void) {
    systick_config(); //ϵͳʱ�ӳ�ʼ��
	TIM3_Init(30000,10000);	//��ʱ���жϳ�ʼ��
	gd_XII_systeminit();    //ʵ���������ʼ��
	HC595_GPIO_Config();	 //HC595��ʼ��
	
	OLED_Gpio_Init();  		//OLED gpio ��ʼ��
	OLED_Init();			//OLED��ʼ��
	
	dac_config();	//DAC��ʼ��
	adc_gpio_config();	//ADC gpio��ʼ��
	adc_config();  //ADC��ʼ��  
	dipinit();
																					//��ʼ��8�����뿪��	
	
	gd_eval_key_init(USER1_KEY,KEY_MODE_EXTI);		//K1��ʼ�����ж�ģʽ
	gd_eval_key_init(USER2_KEY,KEY_MODE_EXTI);		//K2��ʼ�����ж�ģʽ
    gd_eval_key_init(USER3_KEY,KEY_MODE_EXTI);		//K3��ʼ�����ж�ģʽ
	gd_eval_key_init(USER4_KEY,KEY_MODE_EXTI);		//K4��ʼ�����ж�ģʽ

}
//ADC��ȡ��ѹֵ��ת������ʵ��ѹֵ
float adc_read_data(void)
{
	 adc_software_trigger_enable(ADC0, ADC_INSERTED_CHANNEL);
    /* delay a time in milliseconds */
    delay_1ms(50);
    /* read smoke adc data*/
   adc_value = ADC_IDATA0(ADC0);

	return adc_value*3.3/4096;
}


//�������ʾ
void shumaguan_play(char *arr)
{
	uint8_t i;
	for(i = 0;i < 5;i++)
	{
		if(i == 0)
		{
			if(arr[i] == '0')		//��С����
				HC595_SelecTube(3-i,16);
			else if(arr[i] == '1')
				HC595_SelecTube(3-i,17);
			else if(arr[i] == '2')
				HC595_SelecTube(3-i,18);
			else if(arr[i]=='3')
				HC595_SelecTube(3-i,19);
			else if(arr[i]=='4')
				HC595_SelecTube(3-i,20);
			else if(arr[i]=='5')
				HC595_SelecTube(3-i,21);
			else if(arr[i]=='6')
				HC595_SelecTube(3-i,22);
			else if(arr[i]=='7')
				HC595_SelecTube(3-i,23);
			else if(arr[i]=='8')
				HC595_SelecTube(3-i,24);
			else if(arr[i]=='9')
				HC595_SelecTube(3-i,25);
		}
		else if(i != 1)//�ų��ڶ�λ��С����
		{
			if(arr[i] == '0')
				HC595_SelecTube(4-i,0);
			else if(arr[i] == '1')
				HC595_SelecTube(4-i,1);
			else if(arr[i] == '2')
				HC595_SelecTube(4-i,2);
			else if(arr[i]=='3')
				HC595_SelecTube(4-i,3);
			else if(arr[i]=='4')
				HC595_SelecTube(4-i,4);
			else if(arr[i]=='5')
				HC595_SelecTube(4-i,5);
			else if(arr[i]=='6')
				HC595_SelecTube(4-i,6);
			else if(arr[i]=='7')
				HC595_SelecTube(4-i,7);
			else if(arr[i]=='8')
				HC595_SelecTube(4-i,8);
			else if(arr[i]=='9')
				HC595_SelecTube(4-i,9);
		}
	}
}

		
//ʵ��1 ��������DAC���
void test2(void) {
	while(1){
		char str[4];
		if(dac_value1>3.3){
			dac_value1=0.0;
			OLED_Clear();
			OLED_ShowString(0,4,"DAC MAX");
			delay_1ms(500);
			OLED_Clear();
		}
		uint16_t dac_register_value = (uint16_t)((dac_value1 / 3.3) * 4096);
		DAC_OUT_VAL1 = dac_register_value; 
		DAC_OUT_VAL = DAC_OUT_VAL1*16;
		dac_data_set(DAC0,DAC_ALIGN_12B_R,DAC_OUT_VAL);
		sprintf(str,"%.3f",dac_value1);
		OLED_ShowString(0,0,"DAC:");
		OLED_ShowString(0,2,str);
		OLED_ShowString(40,2,"V");
	}	


}
//ʵ��2 ��ʱ����8*8����LEDд����
void test3(void) {	


}

//ѡ��ʵ��ADC��ȡ��ѹֵ
void test1(void) {
	adc_output_value = adc_read_data(); 
	adc_read_data();
	sprintf(arr,"%.3f",adc_output_value); 	
	while(1){
		shumaguan_play(arr); 
	}
}
	

//��д8*8LED��ʾ�ʻ�
void led_play(void)	{
	if(tim3_count==0){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row_clear[i]);
			HC595_Send_Byte(cal_clear[i]);
			HC595_CS();
		}
	}
	if(tim3_count==1){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row1[i]);
			HC595_Send_Byte(core1[i]);
			HC595_CS();
		}
	}
	if(tim3_count==2){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row2[i]);
			HC595_Send_Byte(core2[i]);
			HC595_CS();
		}
	}
	if(tim3_count==3){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row3[i]);
			HC595_Send_Byte(core3[i]);
			HC595_CS();
		}
	}
	if(tim3_count==4){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row4[i]);
			HC595_Send_Byte(core4[i]);
			HC595_CS();
		}
	}
	if(tim3_count==5){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row5[i]);
			HC595_Send_Byte(core5[i]);
			HC595_CS();
		}
	}
	if(tim3_count==6){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row6[i]);
			HC595_Send_Byte(core6[i]);
			HC595_CS();
		}
	}
	if(tim3_count==7){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row7[i]);
			HC595_Send_Byte(core7[i]);
			HC595_CS();
		}
	}
	if(tim3_count==8){
		for(i=0;i<7;i++){
			HC595_Send_Byte(row_clear[i]);
			HC595_Send_Byte(cal_clear[i]);
			HC595_CS();
		}
	}		

}


//��д�ĸ������жϷֱ�ı�DAC����ĸ�������
//����1
void EXTI2_IRQHandler(void) {
		if (RESET != exti_interrupt_flag_get(USER1_KEY_EXTI_LINE)) {
			dac_value1 +=1.0;
			exti_interrupt_flag_clear(USER1_KEY_EXTI_LINE);	
		}	
}
//����2
void EXTI3_IRQHandler(void) {
		if (RESET != exti_interrupt_flag_get(USER2_KEY_EXTI_LINE)) {
		dac_value1 +=0.1;
		exti_interrupt_flag_clear(USER2_KEY_EXTI_LINE);	
		}
		
}
//����3
void EXTI4_IRQHandler(void) {
		if (RESET != exti_interrupt_flag_get(USER3_KEY_EXTI_LINE)) {
			dac_value1 +=0.01;
			exti_interrupt_flag_clear(USER3_KEY_EXTI_LINE);
		}
		
}
//����4
void EXTI9_5_IRQHandler(void) {
		if (RESET != exti_interrupt_flag_get(USER4_KEY_EXTI_LINE)) {
			dac_value1 +=0.001;
			exti_interrupt_flag_clear(USER4_KEY_EXTI_LINE);
		}
}