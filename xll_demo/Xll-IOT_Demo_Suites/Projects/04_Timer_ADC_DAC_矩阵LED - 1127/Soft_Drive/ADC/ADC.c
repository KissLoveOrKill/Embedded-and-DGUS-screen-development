#include "gd32f4xx.h"
#include "ADC.h"
#include "systick.h"

void adc_gpio_config(void)			//程控放大电路引脚定义
{
		rcu_periph_clock_enable(RCU_GPIOD);
		rcu_periph_clock_enable(RCU_GPIOE);

		gpio_mode_set(A_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, A_GPIO_PIN);
		gpio_output_options_set(A_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, A_GPIO_PIN); /* A */
		
		gpio_mode_set(B_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, B_GPIO_PIN);
		gpio_output_options_set(B_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, B_GPIO_PIN);	/* B */
		
		gpio_mode_set(C_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, C_GPIO_PIN);
		gpio_output_options_set(C_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, C_GPIO_PIN);	/* C */

		gpio_bit_reset(A_GPIO_PORT,A_GPIO_PIN);
		gpio_bit_reset(B_GPIO_PORT,B_GPIO_PIN);
		gpio_bit_reset(C_GPIO_PORT,C_GPIO_PIN);
}

void adc_config(void)
{

		rcu_periph_clock_enable(RCU_GPIOC);
		gpio_mode_set(GPIOC, GPIO_MODE_ANALOG , GPIO_PUPD_NONE, GPIO_PIN_2);

    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC0);
    /* config ADC clock */
	
    adc_clock_config(ADC_ADCCK_PCLK2_DIV8);
    /* ADC SCAN function enable */
    adc_special_function_config(ADC0,ADC_SCAN_MODE,ENABLE);  
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0,ADC_DATAALIGN_RIGHT);
    /* ADC mode config */
    adc_sync_mode_config(ADC_SYNC_MODE_INDEPENDENT);
    
    /* ADC channel length config */
    adc_channel_length_config(ADC0,ADC_INSERTED_CHANNEL,1);
    /* ADC temperature sensor channel config */
    adc_inserted_channel_config(ADC0, 0, ADC_CHANNEL_12, ADC_SAMPLETIME_144);
    /* ADC trigger config */
    //adc_external_trigger_source_config(ADC0, ADC_INSERTED_CHANNEL, ADC0_1_2_EXTTRIG_INSERTED_NONE);
		adc_software_trigger_enable(ADC0, ADC_INSERTED_CHANNEL);
    /* ADC external trigger enable */
    adc_external_trigger_config(ADC0,ADC_INSERTED_CHANNEL,ENABLE);
  
    /* enable ADC interface */
    adc_enable(ADC0);
    /* delay a time in milliseconds */
    delay_1ms(1);    
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);
	
}

void rcu_adc_config(void)
{
    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC0);
    /* config ADC clock */
    adc_clock_config(ADC_ADCCK_PCLK2_DIV4);
}

void adc_insert_config(void)
{
    /* ADC channel length config */
    adc_channel_length_config(ADC0,ADC_INSERTED_CHANNEL,3);

    /* ADC temperature sensor channel config */
    adc_inserted_channel_config(ADC0,0,ADC_CHANNEL_16,ADC_SAMPLETIME_144);
    /* ADC internal reference voltage channel config */
    adc_inserted_channel_config(ADC0,1,ADC_CHANNEL_17,ADC_SAMPLETIME_144);
    /* ADC 1/4 voltate of external battery config */
    adc_inserted_channel_config(ADC0,2,ADC_CHANNEL_18,ADC_SAMPLETIME_144);

    /* ADC external trigger enable */
    adc_external_trigger_config(ADC0,ADC_INSERTED_CHANNEL,DISABLE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0,ADC_DATAALIGN_RIGHT);
    /* ADC SCAN function enable */
    adc_special_function_config(ADC0,ADC_SCAN_MODE,ENABLE);
    /* ADC Vbat channel enable */
    adc_channel_16_to_18(ADC_VBAT_CHANNEL_SWITCH,ENABLE);
    /* ADC temperature and Vrefint enable */
    adc_channel_16_to_18(ADC_TEMP_VREF_CHANNEL_SWITCH,ENABLE);
    
    /* enable ADC interface */
    adc_enable(ADC0);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);
}



