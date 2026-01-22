#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "systick.h"
#include "test.h"
#include <stdio.h>
#include <stdlib.h>
#include "user.h"
#include "E53_IA1.h"
#include "USART5.h"
#include "PWM.h"

void beep(uint32_t t);
void led_control(int num);
int add_value(void);  
void threshold_set(void);

E53_IA1_Data_TypeDef E53_IA1_Data;
volatile uint8_t uart5_rx_buffer[20];
volatile uint8_t motor_speed = 3;
volatile uint8_t mode_select= 0 ;	

uint16_t message[] = {0, 0, 0}; 
uint16_t threshold_value[6] = {50, 50, 50, 50, 50, 50}; // sensitivity 
uint8_t threshold_read[] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25}; 
uint8_t threshold_write[] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16}; 
char txt[100]; 
uint8_t mode = 0;


//初始化 系统时钟、XLL\拨码开关、OLED、智慧农业模块等按需编写
void system_init(void) {
    systick_config(); //系统滴答时钟初始化
	gd_XII_systeminit();	//xll实验箱初始化
	
	usart0Init(EVAL_COM0,115200);//串口初始化
	Init_E53_IA1();//情景模块初始化 若调用情景模块 实物一定要连接 否则无法正常初始化
	dipinit();//拨码开关的初始化
	
	diwin_init(115200U); //串口屏初始化
   //OLED初始化(可添加进来调试用，参考以前的OLED使用)
    motor_gpio_config();
    gd_gpio_init(); // 蜂鸣器等初始化 
    timer_config();//定时器初始化 
    timer3_config();//led定时器初始化

}





//程序编写
void test1(void) {
	while(0x1A==uart5_rx_buffer[5]){
		delay_1ms(100);
		while(0x01==uart5_rx_buffer[8]){
			gd_eval_led_on(LED1);
		}
		while(0x00==uart5_rx_buffer[8]){
			gd_eval_led_off(LED1);
		}
	}
	while(0x11==uart5_rx_buffer[5]){
		delay_1ms(100);
		while(0x01==uart5_rx_buffer[8]){
			gd_eval_led_on(LED2);
		}
		while(0x00==uart5_rx_buffer[8]){
			gd_eval_led_off(LED2);
		}
	}
	while(0x12==uart5_rx_buffer[5]){
		delay_1ms(100);
		while(0x01==uart5_rx_buffer[8]){
			gd_eval_led_on(LED3);
		}
		while(0x00==uart5_rx_buffer[8]){
			gd_eval_led_off(LED3);
		}
	}
	while(0x13==uart5_rx_buffer[5]){
		delay_1ms(100);
		while(0x01==uart5_rx_buffer[8]){
			gd_eval_led_on(LED4);
		}
		while(0x00==uart5_rx_buffer[8]){
			gd_eval_led_off(LED4);
		}
	}
	while(0x14==uart5_rx_buffer[5]){
		delay_1ms(100);
		while(0x01==uart5_rx_buffer[8]){
			gd_eval_led_on(LED5);
		}
		while(0x00==uart5_rx_buffer[8]){
			gd_eval_led_off(LED5);
		}
	}
}

void test2(void) {
	threshold_set();
	E53_IA1_Read_Data();
	message[0] = (uint16_t)E53_IA1_Data.Lux;
	message[1] = (uint16_t)E53_IA1_Data.Temperature;
	message[2] = (uint16_t)E53_IA1_Data.Humidity;

	WRITE_Lux((uint16_t)E53_IA1_Data.Lux);
	if(message[0]<threshold_value[0]){
		led_control(5);
	}
	else{
		led_control(0);
	}
	threshold_set();
	delay_1ms(200);

	WRITE_Tem((uint16_t)E53_IA1_Data.Temperature);
	if(message[1]>threshold_value[2]){
		beep(500);
	}
	threshold_set();
	delay_1ms(200);

	WRITE_Hum((uint16_t)E53_IA1_Data.Humidity);
	if(message[2]<threshold_value[4]){
		mode_select = 1;
	}
	else{
		mode_select = 0;
	}
	threshold_set();
	delay_1ms(200);

}
void beep(uint32_t t) { 
  gpio_bit_set(GPIOD, GPIO_PIN_12); 
  //delay_1ms(t); 
  for(int i=0; i<t/50; i++) { delay_1ms(50); threshold_set(); }
  gpio_bit_reset(GPIOD, GPIO_PIN_12); 
  //delay_1ms(t); 
  for(int i=0; i<t/50; i++) { delay_1ms(50); threshold_set(); }
}

void led_control(int num){
	switch(num){
		case 0:
			gd_eval_led_off(LED1);
			gd_eval_led_off(LED2);
			gd_eval_led_off(LED3);
			gd_eval_led_off(LED4);
			gd_eval_led_off(LED5);
			break;
		case 5:
			gd_eval_led_on(LED5);
		case 4:
			gd_eval_led_on(LED4);
		case 3:
			gd_eval_led_on(LED3);
		case 2:
			gd_eval_led_on(LED2);
		case 1:
			gd_eval_led_on(LED1);
			break;
		default:
			break;
	}
	
}
char lastc = '\0'; 
void threshold_set(){
	for(int i=0;i<6;i++){
		if(uart5_rx_buffer[5]==threshold_read[i]){
			threshold_value[i] += add_value();
			WRITE_Something(threshold_value[i],threshold_write[i]);
			delay_1ms(200);
			uart5_rx_buffer[5] = 0;
		}
	}
}

int add_value(){
	switch(uart5_rx_buffer[8]){
		case 0x01:
			return 10;
		case 0x02:
			return -10;
		case 0x03:
			return 1;
		case 0x04:
			return -1;
		default:
			return 0;
	}
}
