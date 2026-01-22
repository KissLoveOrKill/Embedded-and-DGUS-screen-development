#ifndef _ADC_H
#define _ADC_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f4xx.h"

#define 	A_GPIO_PORT			GPIOE
#define 	A_GPIO_PIN			GPIO_PIN_6

#define 	B_GPIO_PORT			GPIOD
#define 	B_GPIO_PIN			GPIO_PIN_11
	 
#define 	C_GPIO_PORT			GPIOD
#define 	C_GPIO_PIN			GPIO_PIN_6

void adc_gpio_config(void);
void rcu_adc_config(void);
void adc_config(void);

	 
	 
	

#ifdef cplusplus
}
#endif

#endif

