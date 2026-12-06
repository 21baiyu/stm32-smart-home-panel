#ifndef WIFI_H
#define WIFI_H

#include "stm32f4xx.h"

typedef struct WIFI_INFO_TYPE
{
	char buf[1024];
	int  size;
	u8   flag;
}WIFI_info;

extern WIFI_info wifi_info;
extern u8 wifi_mqtt_ok;		/* 1: 已连上巴法云 */

/* BaFa cloud MQTT server: mqtt.bemfa.com:9501 */
#define BAFA_IP			"bemfa.com"
#define BAFA_Port		9501
#define BAFA_Key		"******"

/* device topics on BaFa cloud */
#define BAFA_Led		"B8nCmQqql002"	/* light   */
#define BAFA_Fan		"2jP53blY4003"	/* fan     */
#define BAFA_Sesor		"0JCj5WjlV004"	/* temp/humidity sensor */
#define BAFA_Body		"QaqwVfEE5015"	/* body temperature sensor (MLX90614) */
#define BAFA_Door		"7RL83adf014"	/* door/window sensor (sg90) */

/* TODO: replace with the key of your "time" device on BaFa cloud.
 * The cloud publishes "HH:MM:SS" or "YYYY-MM-DD HH:MM:SS" to this topic. */
#define BAFA_Time		"time00000001"

void wifi_pin_init(u32 band);
void USART2_send_byte(u8 data);
u8   USART2_recv_byte(void);
void usart2_send_str(char *str);
u8   wifi_AT_check(char *AT,char *ack,u32 timeout);
void baidu_connect(void);
void onenet_connect(void);
void bafayun_connect(void);
u8   wifi_publish(char *topic, char *message);
char *wifi_get_msg(void);

#endif
