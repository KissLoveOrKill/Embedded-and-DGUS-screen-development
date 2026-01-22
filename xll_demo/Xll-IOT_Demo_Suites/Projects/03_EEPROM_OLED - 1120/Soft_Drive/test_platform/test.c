#include "gd32f4xx.h"
#include "gd32f4xx_XII-IOT.h"
#include "oled.h"
#include "at24cxx.h"
#include "i2c.h"
#include "bmp.h"
#include "test.h"
#include "systick.h"
#include <stdlib.h>
#include "user.h"
uint8_t tab[]="2025.11.21+IU";
const uint8_t BUFFER_SIZE=sizeof(tab)/sizeof(tab[0]);
uint8_t i2c_buffer_write[BUFFER_SIZE];
uint8_t i2c_buffer_read[BUFFER_SIZE];
char ReadE2P[BUFFER_SIZE];




/* ϵͳ��ʼ�� */
void systemInit(void) {
	systick_config();                 //ϵͳʱ������
    gd_XII_systeminit();              //ʵ���������ʼ��

	OLED_Gpio_Init();                //OLED�ܽŸ��ó�ʼ������
    OLED_Init();                    //OLED��ʼ��
	
    i2c_gpio_config();              //i2c�ܽ�����
    i2c_config();              //i2c����
    i2c_eeprom_init();               //eeprom��ʼ��
	
    OLED_Clear();//

    gd_eval_key_init(USER1_KEY,KEY_MODE_GPIO);
	gd_eval_key_init(USER2_KEY,KEY_MODE_GPIO);
	gd_eval_key_init(USER3_KEY,KEY_MODE_GPIO);


}


uint8_t i2c_24c02_test(void) {
    uint16_t i;
    /* write data to the EEPROM */
    for(i=0; tab[i]!='\0'; i++) {
        i2c_buffer_write[i] = tab[i];
    }
    OLED_ShowString(0,0,tab);
    eeprom_buffer_write(i2c_buffer_write, EEP_FIRST_PAGE, BUFFER_SIZE);
    eeprom_buffer_read(i2c_buffer_read, EEP_FIRST_PAGE, BUFFER_SIZE);
    OLED_ShowString(0,4,i2c_buffer_read);
    for(i=0; i<BUFFER_SIZE; i++) {
       ReadE2P[i]=i2c_buffer_read[i];
    }
    for(i=0; i<BUFFER_SIZE; i++) {
        if(i2c_buffer_read[i] != i2c_buffer_write[i]) {
            return I2C_FAIL;
        }
    }
    return I2C_OK;
}




/* ����ʵ��	*/
void test1(void) {
    OLED_Clear();
    while(1){
        if(i2c_24c02_test() == I2C_OK) {
            gd_eval_led_on(LED1);
            OLED_ShowCHinese(0,2,1);
        } 
        else {
            gd_eval_led_on(LED2);
            OLED_ShowCHinese(0,2,0);
        }
        while(1){

        }
    }

}



/* ����ʵ��	*/
void test2(void) {
    OLED_DrawBMP(0,0,127,7,BMP1);
    delay_1ms(3000);
    OLED_Clear();
    OLED_DrawBMP(0,0,127,7,BMP2);
    delay_1ms(3000);
    OLED_Clear();
    OLED_DrawBMP(0,0,127,7,img1);
    delay_1ms(3000);
    OLED_Clear();       

}

void test3(void) {
	if(RESET==gd_eval_key_state_get(USER1_KEY)){
			delay_1ms(10);
			if(RESET==gd_eval_key_state_get(USER1_KEY)){
                    OLED_DrawBMP(0,0,127,7,BMP1);
                    delay_1ms(3000);
                    OLED_Clear();

			}
	}
    if(RESET==gd_eval_key_state_get(USER2_KEY)){
			delay_1ms(10);
			if(RESET==gd_eval_key_state_get(USER2_KEY)){
                    OLED_DrawBMP(0,0,127,7,BMP2);
                    delay_1ms(3000);
                    OLED_Clear();

			}
	}
    if(RESET==gd_eval_key_state_get(USER3_KEY)){
            delay_1ms(10);
            if(RESET==gd_eval_key_state_get(USER3_KEY)){
                    OLED_DrawBMP(0,0,127,7,img1);
                    delay_1ms(3000);
                    OLED_Clear();

            }
    }
}

