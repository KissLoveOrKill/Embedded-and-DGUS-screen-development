#ifndef _PWM_H
#define _PWM_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f4xx.h"
	 
extern volatile uint8_t motor_speed ; 
extern volatile uint8_t mode_select ; 
void motor_gpio_config(void);
void timer_config(void);	
void timer3_config(void);		 
void motor_drive(void);
	 	 
#ifdef cplusplus
}
#endif

#endif 




