#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "systick.h"
#include "test.h"
#include "user.h"

#define TEST1_1  0
#define TEST1_2  0
#define TEST1_3  0
#define TEST1_4  1
#define TEST2_1  0
#define TEST2_2  1

void system_init(void) {
		
					systick_config();											
	//³õÊ¼»¯8¸öLEDµÆ
					gd_XII_systeminit();											
	//³õÊ¼»¯8¸ö²¦Âë¿ª¹Ø
					dipinit();
				  //K1³õÊ¼»¯³ÉIOÄ£Ê½
					gd_eval_key_init(USER1_KEY,KEY_MODE_GPIO);
					//K2³õÊ¼»¯³ÉÖÐ¶ÏÄ£Ê
					gd_eval_key_init(USER2_KEY,KEY_MODE_EXTI);
					//K3³õÊ¼»¯³ÉÖÐ¶ÏÄ£Ê
					gd_eval_key_init(USER3_KEY,KEY_MODE_EXTI);
					//K4³õÊ¼»¯³ÉIOÄ£Ê
					gd_eval_key_init(USER4_KEY,KEY_MODE_GPIO);


}

void test1(void) {
#if TEST1_1 > 0 
		//»ù´¡ÊµÑé1£ºÍ¨¹ýÅäÖÃGPIOµãÁÁÊµÑéÏäÉÏµÄLEDµÆ1£»
	gd_eval_led_on(LED1);	

#endif
	
#if TEST1_2 > 0
	  //»ù´¡ÊµÑé2£ºÊ¹ÓÃ²¦Âë¿ª¹ØµãÁÁÊµÑéÏäÉÏµÄLEDµÆ£»
	if(gpio_input_bit_get(DIP1_GPIO_PORT,DIP1_PIN)==SET){
			gd_eval_led_on(LED1);
	}
	if(gpio_input_bit_get(DIP1_GPIO_PORT,DIP1_PIN)==RESET){
			gd_eval_led_off(LED1);
	}
#endif
	
#if TEST1_3 > 0 
		//»ù´¡ÊµÑé3£ºÊ¹ÓÃÂÖÑ¯·½Ê½£¬ÓÃ°´¼ü¿ª¹ØµãÁÁLEDµÆ£»
	if(RESET==gd_eval_key_state_get(USER1_KEY)){
			delay_1ms(10);
			if(RESET==gd_eval_key_state_get(USER1_KEY)){
					gd_eval_led_toggle(LED1);
			}
	}
#endif
	
#if TEST1_4>0
	if(RESET!=exti_interrupt_flag_get(USER2_KEY_EXTI_LINE)){
		gd_eval_led_off(LED3);
		exti_interrupt_flag_clear(USER2_KEY_EXTI_LINE);
	}
	if(RESET!=exti_interrupt_flag_get(USER3_KEY_EXTI_LINE)){
		gd_eval_led_on(LED3);
		exti_interrupt_flag_clear(USER3_KEY_EXTI_LINE);
	}
	
	
#endif
		
	  //»ù´¡ÊµÑé4£ºÊ¹ÓÃÖÐ¶Ï·½Ê½£¬ÓÃ°´¼ü¿ª¹ØµãÁÁLEDµÆ¡£
	  //ÅäÖÃ°´¼üÖÐ¶Ï£¬°´¼ü2¿ØÖÆLED3Ãð£¬°´¼ü3¿ØÖÆLED3ÁÁ
}

void test2(void) {
	
#if TEST2_1 > 0 
//½ø½×ÊµÑé1£ºÊ¹ÓÃ²¦Âë¿ª¹Ø¿ØÖÆLEDµÆµÄÁÁÃð
//µ±²¦Âë¿ª¹Ø1²¦Îª1Ê±£¬½«²¦Âë¿ª¹Ø2Ò²²¦Îª1ÔòLEDµÆË³ÐòÁÁÆð£»
//½«²¦Âë¿ª¹Ø2²¦Îª0¡¢²¦Âë¿ª¹Ø3²¦Îª1ÔòµÆË³ÐòÏ¨Ãð£»
//Èô²¦Âë¿ª¹Ø2¡¢3Í¬Ê±²¦Îª1µÆÁÁÆð£»
//Èô²¦Âë¿ª¹Ø1²¦Îª0£¬ÔòÎÞÂÛ²¦Âë¿ª¹Ø2¡¢3ÎªºÎÖµLEDµÆ¾ù²»ÁÁÆð¡£
		if(gpio_input_bit_get(DIP1_GPIO_PORT,DIP1_PIN)==RESET){     			
			extinguishLEDImmediately();
		}
		else{
				if(gpio_input_bit_get(DIP2_GPIO_PORT,DIP2_PIN)==SET
					&&gpio_input_bit_get(DIP3_GPIO_PORT,DIP3_PIN)==RESET){
							lightLED();
					}
				else if(gpio_input_bit_get(DIP2_GPIO_PORT,DIP2_PIN)==RESET
					&&gpio_input_bit_get(DIP3_GPIO_PORT,DIP3_PIN)==SET){
							extinguishLED();
					}
				else if(gpio_input_bit_get(DIP2_GPIO_PORT,DIP2_PIN)==SET
					&&gpio_input_bit_get(DIP3_GPIO_PORT,DIP3_PIN)==SET){
							lightLEDImmediately();
					}
				else{
						extinguishLEDImmediately();
				}
		}
#endif
		
#if TEST2_2 > 0

//	½ø½×ÊµÑé2£ºÊ¹ÓÃ°´¼ü¿ª¹Ø¿ØÖÆLEDµÆµÄÁÁÃð£º
//	Ê¹ÓÃ°´¼ü¿ª¹Ø¿ØÖÆLEDµÆµÄÁÁÃð£º½«ÈÎÒ»LEDµÆ×÷ÎªÖ¸Ê¾µÆ¡£
//	°´ÏÂ°´¼ü1£¬ËùÓÐLEDµÆÁÁÆð£»
//	¶øºó°´ÏÂ°´¼ü4£¬³ýÖ¸Ê¾µÆÍâËùÓÐµÆ¼ä¸ôÉÁË¸£»
//	ÔÙ´Î³¤°´°´¼ü4£¬µÆÁÁÊ±³¤¼´Îª°´¼üÊ±³¤£»
//	×îºó°´ÏÂ°´¼ü1£¬°üÀ¨Ö¸Ê¾µÆÔÚÄÚµÄËùÓÐµÆÏ¨Ãð£¬´ËÊ±°´ÏÂ°´¼ü4£¬LEDµÆÒ²²»ÁÁÆð¡£
//	´ËÀý³Ì½«LED1×÷ÎªÖ¸Ê¾µÆ£
	uint8_t l1f=0;
	uint8_t l1s=0;
	uint8_t l4f=0;
	uint8_t l4s=0;
	
		while(1){
			if(RESET==gd_eval_key_state_get(USER1_KEY)){
				delay_1ms(50);
				if(RESET==gd_eval_key_state_get(USER1_KEY)){
					while(RESET==gd_eval_key_state_get(USER1_KEY)&&l4f==0){
						if(l4f==0)
							l1f=1;
					}
					while(RESET==gd_eval_key_state_get(USER1_KEY)&&l4s==1){
						l1s=1;
					}
					delay_1ms(50);
				}
			}
			if(RESET==gd_eval_key_state_get(USER4_KEY)){
				delay_1ms(50);
				if(RESET==gd_eval_key_state_get(USER4_KEY)){
					while(RESET==gd_eval_key_state_get(USER4_KEY)&&l4f==1&&l1s==0){
						lightLEDImmediately();
						l4s=1;
					}
					while(RESET==gd_eval_key_state_get(USER4_KEY)){
						l4f=1;
					}
					delay_1ms(50);
				}
			}
			if(l1f==1&&l4f==0&&l4s==0&&l1s==0){lightLEDImmediately();}
			else if(l1f==1&&l4f==1&&l4s==0&&l1s==0){flashLED();}
			else if(l4s==1&&l1s==0){
				gd_eval_led_off(LED2);
				gd_eval_led_off(LED3);
				gd_eval_led_off(LED4);
				gd_eval_led_off(LED5);
				gd_eval_led_off(LED6);
				gd_eval_led_off(LED7);
				gd_eval_led_off(LED8);
			}
			else if(l1s==1){extinguishLEDImmediately();}
		}
	
#endif
}

void test3(void) {

}

void lightLED(void){
	gd_eval_led_on(LED1);
	delay_1ms(100);
	gd_eval_led_on(LED2);
	delay_1ms(100);
	gd_eval_led_on(LED3);
	delay_1ms(100);
	gd_eval_led_on(LED4);
	delay_1ms(100);
	gd_eval_led_on(LED5);
	delay_1ms(100);
	gd_eval_led_on(LED6);
	delay_1ms(100);
	gd_eval_led_on(LED7);
	delay_1ms(100);
  gd_eval_led_on(LED8);
	delay_1ms(100);
}
void extinguishLED(void){
	gd_eval_led_off(LED1);
	delay_1ms(100);
	gd_eval_led_off(LED2);
	delay_1ms(100);
	gd_eval_led_off(LED3);
	delay_1ms(100);
	gd_eval_led_off(LED4);
	delay_1ms(100);
	gd_eval_led_off(LED5);
	delay_1ms(100);
	gd_eval_led_off(LED6);
	delay_1ms(100);
	gd_eval_led_off(LED7);
	delay_1ms(100);
  gd_eval_led_off(LED8);
	delay_1ms(100);
}
void lightLEDImmediately(void){
	gd_eval_led_on(LED1);
	gd_eval_led_on(LED2);
	gd_eval_led_on(LED3);
	gd_eval_led_on(LED4);
	gd_eval_led_on(LED5);
	gd_eval_led_on(LED6);
	gd_eval_led_on(LED7);
  gd_eval_led_on(LED8);
}
void extinguishLEDImmediately(void){
	gd_eval_led_off(LED1);
	gd_eval_led_off(LED2);
	gd_eval_led_off(LED3);
	gd_eval_led_off(LED4);
	gd_eval_led_off(LED5);
	gd_eval_led_off(LED6);
	gd_eval_led_off(LED7);
  gd_eval_led_off(LED8);
}
void flashLED(void){
	gd_eval_led_on(LED2);
	delay_1ms(50);
	gd_eval_led_on(LED3);
	delay_1ms(50);
	gd_eval_led_on(LED4);
	delay_1ms(50);
	gd_eval_led_on(LED5);
	delay_1ms(50);
	gd_eval_led_on(LED6);
	delay_1ms(50);
	gd_eval_led_on(LED7);
	delay_1ms(50);
  gd_eval_led_on(LED8);
	delay_1ms(50);
	extinguishLEDImmediately();
}




