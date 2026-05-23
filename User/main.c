#include "stm32f10x.h"
#include "SysTick.h"
#include "led.h"
#include "usart.h"
#include "tftlcd.h"
#include "adc_temp.h" // 1. ������д�õ��ڲ��¶�ͷ�ļ�
#include "wifi_function.h"
// ��ʽ���� tftlcd.c ����ʵ�Ļ�����ɫ����
extern u16 FRONT_COLOR; 
u8 cam_image_buf[32*24*2]; 
// �������� wifi_function.c ���ҵ����
extern void ESP8266_STA_TCP_Client(void);
extern void WiFi_Config(void);
void MQTT_Publish_Temp(void)
{
	char temp_str[16] = {0};
	char pub_cmd[150] = {0};
	
	// ????
	int raw_temp = Get_Temperture(); 
	
	// ????
	sprintf(temp_str, "%d.%02d C", raw_temp / 100, raw_temp % 100); 

	// ????
	FRONT_COLOR = RED; 
	LCD_ShowString(120, 140, 80, 16, 16, (u8 *)temp_str);
	FRONT_COLOR = BLUE; 

	// MQTT ??
	sprintf(pub_cmd, "AT+MQTTPUB=0,\"chat/room\",\"{\\\"temp\\\":\\\"%s\\\"}\",0,0", temp_str);
	ESP8266_Cmd(pub_cmd, "OK", NULL, 1000);
}

int main(void)
{	
	SysTick_Init(72);
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  
	
	USART1_Init(115200);
	LED_Init();
	
	/* ------------- ????? ------------- */
	TFTLCD_Init();       
	LCD_Clear(WHITE);
	
	FRONT_COLOR = BLUE; 
	LCD_ShowString(30, 40, 200, 16, 16, (u8 *)"STM32 + ESP8266 MQTT Demo");
	LCD_ShowString(30, 70, 200, 16, 16, (u8 *)"Client: clean_start_1234");
	LCD_ShowString(30, 100, 200, 16, 16, (u8 *)"Topic: chat/room");
	LCD_ShowString(30, 140, 200, 16, 16, (u8 *)"Inner Temp: ");
	/* -------------------------------------- */

	ADC_Temp_Init();
	WiFi_Config();       
	ESP8266_STA_TCP_Client();
   
	while(1)
	{
		MQTT_Publish_Temp();
		delay_ms(10000);
		
		// ==========================
		// ???????
		// ==========================
		/*if(USART1_RX_STA & 0x8000)
		{
			len = USART1_RX_STA & 0x3FFF;
			
			// ???? k ?????????
			for(k=0; k<len; k++)
			{
				if(k < 32*24*2)
					cam_image_buf[k] = USART1_RX_BUF[k];
			}
			
			// ??????????
			LCD_ShowPicture(0, 0, 32, 24, cam_image_buf);
			
			// ????
			USART1_RX_STA = 0;
		}*/
	}
}