#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "PWM.h"
#include "systick.h"
#include <stdio.h>

uint16_t phase[]={0x0200,0x0100,0x0080,0x0040};
/**
    \brief      configure the GPIO ports
    \param[in]  none
    \param[out] none
    \retval     none
  */
volatile uint8_t step_index = 0;
extern volatile uint8_t mode_select; 
volatile uint8_t led2_duty = 0;
    //PWM输出模式
void motor_gpio_config(void)
{
    rcu_periph_clock_enable(RCU_GPIOC);
		rcu_periph_clock_enable(RCU_TIMER7);

    
   /**Configure PC6 PC7 PC8 PC9(TIMER7 CH0 CH1 CH2 CH3) as alternate function*/
	
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_6);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_7);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_8);
	
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_9);	
	
		gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_6);
    gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_7);
    gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_8);
		gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_9);

}
  


              //GPIO输出模式
//void motor_gpio_config(void)
//{
//    rcu_periph_clock_enable(RCU_GPIOC);
//    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_6);
//    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_6);

//    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_7);
//    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_7);

//    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_8);
//    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_8);
//	
//    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_9);
//    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,GPIO_PIN_9);	
//}

/**
    \brief      configure the TIMER peripheral
    \param[in]  none
    \param[out] none
    \retval     none
  */
void timer_config(void)
{

 
    /* -----------------------------------------------------------------------
    TIMER1 configuration: generate 3 PWM signals with 3 different duty cycles:
    TIMER1CLK = SystemCoreClock / 200 = 1MHz

    TIMER1 channel1 duty cycle = (4000/ 16000)* 100  = 25%
    TIMER1 channel2 duty cycle = (8000/ 16000)* 100  = 50%
    TIMER1 channel3 duty cycle = (12000/ 16000)* 100 = 75%
    ----------------------------------------------------------------------- */
    timer_oc_parameter_struct timer_ocintpara;
    timer_parameter_struct timer_initpara;
     timer_break_parameter_struct timer_bdtrpara;
	
    rcu_periph_clock_enable(RCU_TIMER7);
    rcu_timer_clock_prescaler_config(RCU_TIMER_PSC_MUL4);

    timer_deinit(TIMER7);

    /* TIMER1 configuration */
    timer_initpara.prescaler         = 199;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 15999;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER7,&timer_initpara);

    /* CH1,CH2 and CH3 configuration in PWM mode1 */
    timer_ocintpara.ocpolarity  = TIMER_OC_POLARITY_HIGH;
    timer_ocintpara.outputstate = TIMER_CCX_ENABLE;
		
    timer_ocintpara.ocnpolarity = TIMER_OCN_POLARITY_HIGH;
    timer_ocintpara.outputnstate = TIMER_CCXN_ENABLE;
    timer_ocintpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
    timer_ocintpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;

		timer_channel_output_config(TIMER7,TIMER_CH_0,&timer_ocintpara);
    timer_channel_output_config(TIMER7,TIMER_CH_1,&timer_ocintpara);
    timer_channel_output_config(TIMER7,TIMER_CH_2,&timer_ocintpara);
    timer_channel_output_config(TIMER7,TIMER_CH_3,&timer_ocintpara);



    // CH0:
    timer_channel_output_pulse_value_config(TIMER7, TIMER_CH_0, 15999);
     timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_LOW);
    timer_channel_output_shadow_config(TIMER7, TIMER_CH_0, TIMER_OC_SHADOW_DISABLE);
		
    // CH1:
  timer_channel_output_pulse_value_config(TIMER7, TIMER_CH_1, 15999);
     timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_LOW);
    timer_channel_output_shadow_config(TIMER7, TIMER_CH_1, TIMER_OC_SHADOW_DISABLE);		

    // CH2:
   timer_channel_output_pulse_value_config(TIMER7, TIMER_CH_2, 15999);
     timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_LOW);
    timer_channel_output_shadow_config(TIMER7, TIMER_CH_2, TIMER_OC_SHADOW_DISABLE);
   
    // CH3:
 timer_channel_output_pulse_value_config(TIMER7, TIMER_CH_3, 15999) ;
    timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_LOW);
    timer_channel_output_shadow_config(TIMER7, TIMER_CH_3, TIMER_OC_SHADOW_DISABLE);
  //    ʱ      
    timer_bdtrpara.runoffstate     = TIMER_ROS_STATE_DISABLE;
    timer_bdtrpara.ideloffstate    = TIMER_IOS_STATE_DISABLE;
    timer_bdtrpara.deadtime        = 100;  
    timer_bdtrpara.breakpolarity   = TIMER_BREAK_POLARITY_LOW;
    timer_bdtrpara.outputautostate = TIMER_OUTAUTO_ENABLE;
    timer_bdtrpara.protectmode     = TIMER_CCHP_PROT_OFF;
    timer_bdtrpara.breakstate      = TIMER_BREAK_DISABLE;
    timer_break_config(TIMER7, &timer_bdtrpara);

    timer_primary_output_config(TIMER7,ENABLE);
    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(TIMER7);
    /* auto-reload preload enable */
    timer_enable(TIMER7);
}

void timer3_config(void)
{
    timer_parameter_struct timer_initpara;

    // TIMER3
    rcu_periph_clock_enable(RCU_TIMER3);
    timer_deinit(TIMER3);


    timer_initpara.prescaler         = 199;          //分频，f=200M/200=1MHz
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 1000*motor_speed;         // 周期设置
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER3, &timer_initpara);
 	
    timer_interrupt_enable(TIMER3, TIMER_INT_UP);
    nvic_irq_enable(TIMER3_IRQn, 3, 3);

    timer_enable(TIMER3);
}
//调速
//void timer7_config(uint16_t period)
//{

//}

//void timer3_config(uint16_t period)
//{
//}



// ...existing code...
void TIMER3_IRQHandler(void)
{
    if (timer_interrupt_flag_get(TIMER3, TIMER_INT_UP)) {

        timer_interrupt_flag_clear(TIMER3, TIMER_INT_UP);

        /* 停止模式：关闭驱动并熄灭 LED */
        if (mode_select == 0) {
            timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_LOW);
            timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_LOW);
            timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_LOW);
            timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_LOW);
            return;
        }
        /* 更新步进方向（原逻辑） */
        if (mode_select == 1) {
            step_index = (step_index + 1) % 4;
        } else {
            step_index = (step_index + 3) % 4;
        }

        switch (step_index) {
            case 0:
                timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_PWM1);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_HIGH);
                break;
            case 1:
                timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_PWM1);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_HIGH);
                break;
            case 2:
                timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_PWM1);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_HIGH);
                break;
            case 3:
                timer_channel_output_mode_config(TIMER7, TIMER_CH_0, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_1, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_2, TIMER_OC_MODE_HIGH);
                timer_channel_output_mode_config(TIMER7, TIMER_CH_3, TIMER_OC_MODE_PWM1);
                break;
        }

    }
}

	// GPIO 简单模式
//	void motor_fanz(uint8_t speed)
//{
//	gpio_bit_set(GPIOC,GPIO_PIN_6);
//	gpio_bit_reset(GPIOC,GPIO_PIN_7);
//	gpio_bit_reset(GPIOC,GPIO_PIN_8);
//	gpio_bit_reset(GPIOC,GPIO_PIN_9);
//	delay_1ms(speed);
//	gpio_bit_reset(GPIOC,GPIO_PIN_6);
//	gpio_bit_set(GPIOC,GPIO_PIN_7);
//	gpio_bit_reset(GPIOC,GPIO_PIN_8);
//	gpio_bit_reset(GPIOC,GPIO_PIN_9);
//	delay_1ms(speed);
//	gpio_bit_reset(GPIOC,GPIO_PIN_6);
//	gpio_bit_reset(GPIOC,GPIO_PIN_7);
//	gpio_bit_set(GPIOC,GPIO_PIN_8);
//	gpio_bit_reset(GPIOC,GPIO_PIN_9);
//	delay_1ms(speed);
//	gpio_bit_reset(GPIOC,GPIO_PIN_6);
//	gpio_bit_reset(GPIOC,GPIO_PIN_7);
//	gpio_bit_reset(GPIOC,GPIO_PIN_8);
//	gpio_bit_set(GPIOC,GPIO_PIN_9);
//	delay_1ms(speed);
//}

void pwm_led2_timer_init(void)
{
    timer_parameter_struct timer_initpara;

    /* 开启 TIMER2 时钟并复位 */
    rcu_periph_clock_enable(RCU_TIMER2);
    timer_deinit(TIMER2);

    /* 设置 TIMER2 为 1MHz 时钟，周期 1000 -> 更新频率约 1000Hz */
    timer_initpara.prescaler         = 199;          // 200M / 200 = 1MHz (根据你平台注释)
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 1000;         // 1kHz 更新
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2, &timer_initpara);

    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    nvic_irq_enable(TIMER2_IRQn, 2, 2);

    timer_enable(TIMER2);
}

void TIMER2_IRQHandler(void)
{
    if (timer_interrupt_flag_get(TIMER2, TIMER_INT_UP)) {
        timer_interrupt_flag_clear(TIMER2, TIMER_INT_UP);

        static uint8_t pwm_counter = 0;
        const uint8_t PWM_MAX = 100; /* 分辨率 0..99 */

        pwm_counter++;
        if (pwm_counter >= PWM_MAX) pwm_counter = 0;

        if (pwm_counter < led2_duty) {
            gd_eval_led_on(LED2);
        } else {
            gd_eval_led_off(LED2);
        }
    }
}

void pwm_set_led2_duty(uint8_t duty)
{
    if (duty > 100) duty = 100;
    led2_duty = duty;
}
