#include "test.h"
#include "user.h"


 
char machinenum[]= "001";//������д�豸��;
char charused[]="A";//������д�Զ�����;

char t1[]= "6";//������д��ʱ������t1;
char t2[]="3";//������д��ʱ������t2 ;

char TCP_Server_IP[]  = "47.99.144.16";	//о����������IP
char TCP_Server_COM[] = "8051";			//о�����������˿�



u8  res   = 1;//����4Gģ���Լ�
u8 NET_flag   = 2;	//0��ʾTCP�������ѶϿ���1��ʾ����

int main(void)
{  
	system_init();
	while(1){
		 //led_play();
		//test1();
		test2();
		//test3();

	};
}








