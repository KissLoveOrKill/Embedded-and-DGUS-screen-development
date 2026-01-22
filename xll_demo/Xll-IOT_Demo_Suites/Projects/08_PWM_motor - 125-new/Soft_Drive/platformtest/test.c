#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "PWM.h"
#include "test.h"
#include "systick.h"
#include "oled.h"

volatile uint8_t motor_speed = 3;
volatile uint8_t mode_select= 0 ;
float speed=0;
char speed_str[]="3";
char dir[]="012";
extern void pwm_set_led2_duty(uint8_t duty);
extern void pwm_led2_timer_init(void); // 新加声明

typedef enum
{
	forward = 1,
	reverse = 2,
	stop = 0
}motor_mode;

void system_init(void)
{
	systick_config();//系统时钟初始化
	gd_XII_systeminit();//xll外设初始化
	dipinit();//8个拨码开关初始化
	motor_gpio_config();//Configure PC6 PC7 PC8 PC9
	
	timer_config();//PWM配置
	timer3_config();//定时器配置

	pwm_led2_timer_init(); // 初始化 LED2 的独立 PWM 定时器
	pwm_set_led2_duty(0);
	
	OLED_Gpio_Init();//oled引脚配置
	OLED_Init();//oled初始化
	
	
	//按键中断初始化
	gd_eval_key_init(USER1_KEY, KEY_MODE_EXTI);//按键1
	gd_eval_key_init(USER2_KEY, KEY_MODE_EXTI);//按键2

	
}

//基础实验 驱动电机
void test1(void)
{
	
	
}

//进阶实验 控制电机转速转向
void test2(void)
{
	char str[4];
	speed= motor_speed;
	sprintf(str,"%.2f",speed);

	OLED_ShowString(0,0,"Speed:");
	OLED_ShowString(50,0,(uint8_t*)str);
	sprintf(speed_str,"%.2f",speed);

	if(mode_select==forward)
	{
		OLED_ShowString(0,2,"Dir:Forward ");
	}
	else if(mode_select==reverse)
	{
		OLED_ShowString(0,2,"Dir:Reverse ");
	}
	else if(mode_select==stop)
	{
		OLED_ShowString(0,2,"Dir: Stop  ");
	}

}

//   
void EXTI2_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(USER1_KEY_EXTI_LINE)) 
	{
		if(motor_speed++ >= 10)
			motor_speed = 3;
		timer3_config();

        uint8_t duty;
        if (motor_speed <= 3 || mode_select == stop) duty = 0;
        else if (motor_speed >= 10) duty = 100;
        else duty = (uint8_t)((motor_speed - 3) * 100 / (10 - 3));

        pwm_set_led2_duty(duty);
		
		exti_interrupt_flag_clear(USER1_KEY_EXTI_LINE);
	}
	
}

//  
void EXTI3_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(USER2_KEY_EXTI_LINE)) 
	{
		if(mode_select++ >= 2)
		{
			mode_select = 0;
		}

		if(mode_select==0){
			pwm_set_led2_duty(0);
			gd_eval_led_off(LED1);
		}
		else{
			gd_eval_led_on(LED1);
			 uint8_t duty;
            if (motor_speed <= 3) duty = 0;
            else if (motor_speed >= 10) duty = 100;
            else duty = (uint8_t)((motor_speed - 3) * 100 / (10 - 3));
            pwm_set_led2_duty(duty);

		}

		exti_interrupt_flag_clear(USER2_KEY_EXTI_LINE);
	}
}
