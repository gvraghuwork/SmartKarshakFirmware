/*
 * SysInit.h
 *
 *  Created on: Dec 4, 2017
 *      Author: Raghu
 */

#ifndef SYSINIT_H_
#define SYSINIT_H_

#include <unistd.h>
#include <string.h>
#include <stdio.h>

#define DataStartAddr  	0x200000UL
#define	SerialNumAddr	0x204000UL
#define DataSize  		0x200

#define		BufSize			1024

#include "spiflash.h"

#define	SPIFFS_USE_MAGIC	0

void SysStart(void *);					//defined in StartDiag.c
void HardwareMainInit(void);			//defined in StartDiag.c
void SysMainStart(void);				//defined in StartDiag.c
void http_get_task(void *);				//defined in Http_Get.c
void SOCKET_SERVER_Start(void *);		//defined in SocketListen.c
void ClearRelays(void *);				//defined in ReqProc.c
void WaitForConnect(void *);			//defined in Smart_Irrig_main.c
void PwrStatRead(void *);				//defined in Smart_Irrig_main.c
void DiagTask(void *);					//defined in StartDiag.c
int  StringSize(uint8_t *);				//defined in Utils.c
void SysSetupStart(void);				//defined in StartDiag.c
void MD5Calculate( const char *, char *);//defined in Utils.c
void SafeStopMotor(void *);				//defined in ReqProc.c
void MqttTask(void *);					//defind in MqttClient.c

#define WIFI_SSID	"IoTeky"
#define WIFI_PASS	""
#define	AP_NAME		"Smart Karshak"
#define	AP_PASS		"1234567890"

#define		MQTT_PORT		1883
#define 	FilBufSize		1024
#define		DiagPin			2
#define		UserPBPin		0
#define 	StartRelay		4
#define 	StopRelay		15
#define 	RelayOnTime		1000
#define		MotStatPin		5
#define		PhAPin			14
#define		PhBPin			13
#define		PhCPin			12

#define		freq_frc1		23		//frequency of Power lines sampling

#define		SysDelayMs(a)			vTaskDelay(a/portTICK_PERIOD_MS)
#define		STRCAT(buf,name,val,coma)	strcat(buf," \"");strcat(buf,name);strcat(buf,"\" : \"");strcat(buf,val);strcat(send_buf,"\" "coma)

extern int SysDebugOn;		//if this value is 1 debug messages will be printed, it is declared in Smart_Irrig_main.c
extern int DiagLedDur;		//Diagnostic LED Blink duration, it is declared in Smart_Irrig_main.c

//System Configuration Variables, all are declared in StartDiag.c
extern char 	SysUser[];
extern char 	SysPass[];
extern char		StatPass[];
extern char		ConPass[];
extern char 	APName[];
extern char 	APPass[];
extern char		TCPPortNum[];
extern uint16_t TCPportNum;
extern char		MqttServer[];
extern char		MqttUserName[];
extern char 	MqttUserPass[];
extern char 	SerialNum[];
extern char 	ClientID[];
extern char		SubTopic[];
extern char		PubTopic[];
/*
extern char		ddnsserver[];
extern char		PrimDomain[];
extern char		SecDomain[];
extern char		ddnsuser[];
extern char		ddnspass[];
extern char		ipgetURL[];
extern char		DnsUpdateInterval[];
extern uint32_t DnsupdateInterval;
extern char 	MD5ddnspass[];
extern char 	IpUpdateURL[];
*/
extern char rcv_buffer[];  //declared in MqttClient.c
extern char send_buffer[]; //Declared in MqttClient.c

extern int16_t	MotTmOutCntr;		//This is the Motor time out counter if not attended the Motor will be automatically turned off
									//This counter is declared in ReqProc.c, it is incremented and checked for time out.
									//And this counter is attended by SocketListen.c
extern bool OnbyApp;				//if motor is turned on By App

#include "jsmn.h"
//extern jsmn_parser 	SysConfParser;		//Main System configuration Json Parser declared in StartDiag.c
//extern jsmntok_t	SysConfTokens[];		//Contains the Tokens of tokens of JSON object declared in StartDiag.c
//extern uint8_t 		SysConfString[];//System configuration JSON string, declared in StartDiag.c
int jsonget(const char *, jsmntok_t *, const char *, char *, int );//get json value from string, defined in Utils.c

#include <espressif/esp_common.h>
#include <esp8266.h>
#include <esp/uart.h>
//#include "../../open-esplibs/include/esplibs/libnet80211.h"

#include <FreeRTOS.h>
#include <task.h>

extern bool MStatus,PhA,PhB,PhC;  //Power Status Variables, these are declared in StartDiag.c
extern TaskHandle_t xHandleClrRlys;  //it is handle for ClearRelays() function declared in StartDiag.c

#include <ssid_config.h>

#define LWIP_MDNS_RESPONDER 1

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include "lwip/netdb.h"
#include "lwip/dns.h"
#include "lwip/apps/mdns.h"

#include "ReqProc.h"
#endif /* SYSINIT_H_ */
