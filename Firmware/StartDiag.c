/*
 * StartDiag.c
 *
 *  Created on: Dec 11, 2017
 *      Author: Raghu
 */

#include "SysInit.h"

#include "spiflash.h"
#include <dhcpserver.h>

TaskHandle_t xHandleClrRlys=NULL;
bool MStatus,PhA,PhB,PhC,MStatusP1,MStatusP2,PhAP,PhBP,PhCP;
char MStat,PhAStat,PhBStat,PhCStat;
int PwrStatCnt;
int TaskType;

//System Configuration Variables
char 	SysUser[25];
char 	SysPass[25];
char	StatPass[25];
char	ConPass[25];
char 	APName[25];
char 	APPass[25];
char	TCPPortNum[6];
uint16_t TCPportNum;
char	MqttServer[25];
char	MqttUserName[25];
char	MqttUserPass[25];
char	SerialNum[25];
char	ClientID[25];
char	SubTopic[25];
char	PubTopic[25];
/*
char	ddnsserver[25];
char	PrimDomain[25];
char	SecDomain[25];
char	ddnsuser[25];
char	ddnspass[25];
char	ipgetURL[25];
char	DnsUpdateInterval[6];
uint32_t DnsupdateInterval;
char 	MD5ddnspass[40];
char 	IpUpdateURL[100];
*/


void SysStart(void *pvParameters)
{
	jsmn_parser SysConfParser,SerialNumParser;
	jsmntok_t	SysConfTokens[50],SerialNumTokens[20];
	char 	SysConfString[FilBufSize+1],SerialNumString[FilBufSize+1];
	static int numofBytes, btncnt,SerialNumofBytes;
	int jsonstat;
	spiflash_read(DataStartAddr,(uint8_t *)SysConfString,FilBufSize);
	numofBytes = StringSize((uint8_t *)SysConfString);
	SysConfString[numofBytes] = 0;	//End of the string
	spiflash_read(SerialNumAddr,(uint8_t *)SerialNumString,FilBufSize);
	SerialNumofBytes = StringSize((uint8_t *)SerialNumString);
	SerialNumString[SerialNumofBytes] = 0;	//End of the string
	gpio_enable(UserPBPin,GPIO_INPUT);
	btncnt = 0;
//	static int cnttemp;
	while(1)
	{
		SysDelayMs(2000);
		if(gpio_read(UserPBPin)==0)
		{
			DiagLedDur = 1000;
			btncnt++;
			if(btncnt==10)
				break;
			//SysDelayMs(1000);

		}
		else
			break;
	}
	switch(btncnt)
	{
		case 0:
			break;
		case 1:
			break;
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			SysDebugOn = 1;
			break;
		case 10:
			DiagLedDur = 200;	//fase blink to indicate the end of duration.
			spiflash_erase_sector(DataStartAddr);
			SysDelayMs(2000);
			DiagLedDur = 20000;
			gpio_write(DiagPin, 0);//make constant glow of Diag LED
			while(gpio_read(UserPBPin)==0);
			sdk_system_restart();
			break;
	}
	if(numofBytes == 0)
	{
		if(SysDebugOn==1)
			printf("\nNew Hardware....\nPlease Configure the SystemSetup");
		SysSetupStart();
		SysDelayMs(1000);
	}
	else if(SysConfString[0]!='{')
	{
		if(SysDebugOn==1)
			printf("\nSystem Configuration data not found....\nEntering into System Setup");
		spiflash_erase_sector(DataStartAddr);
		SysSetupStart();
		SysDelayMs(1000);
	}
	else
	{
		jsmn_init(&SysConfParser);
		jsonstat = jsmn_parse(&SysConfParser,(const char *)SysConfString,numofBytes,SysConfTokens,
							(sizeof(SysConfTokens)/sizeof(SysConfTokens[0])));
		if((jsonstat<1)||(SysConfTokens[0].type != JSMN_OBJECT))
		{
			printf("\nCorrupted System Configuration...\nPlease update the system configuration...");
			spiflash_erase_sector(DataStartAddr);
			SysSetupStart();
			SysDelayMs(500);		//to print debug messages
		}
		else
		{
			if((jsonget(SysConfString,SysConfTokens,"SysUser",SysUser,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"SysPass",SysPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"APName",APName,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"APPass",APPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"TCPPortNum",TCPPortNum,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"StatPass",StatPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ConPass",ConPass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttServer",MqttServer,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttUserName",MqttUserName,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"MqttUserPass",MqttUserPass,jsonstat)==-1)
			/*		||(jsonget((const char *)SysConfString,SysConfTokens,"IpUpdateURL",ddnsserver,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ddnsserver",ddnsserver,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"PrimDomain",PrimDomain,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"SecDomain",SecDomain,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ddnsuser",ddnsuser,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ddnspass",ddnspass,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"ipgetURL",ipgetURL,jsonstat)==-1)
					||(jsonget((const char *)SysConfString,SysConfTokens,"DnsUpdateInterval",DnsUpdateInterval,jsonstat)==-1) */
			    			)
			{
				if(SysDebugOn == 1)
					printf("Data : %s",SysConfString);
				spiflash_erase_sector(DataStartAddr);
				SysSetupStart();
				SysDelayMs(1000);
			}
			else
			{
			/*
				MD5Calculate(ddnspass,MD5ddnspass);
				TCPportNum = atoi(TCPPortNum);
				DnsupdateInterval = 60*atoi(DnsUpdateInterval); */
				jsmn_init(&SerialNumParser);
				jsonstat = jsmn_parse(&SerialNumParser,(const char *)SerialNumString,SerialNumofBytes,SerialNumTokens,
											(sizeof(SerialNumTokens)/sizeof(SerialNumTokens[0])));
				jsonget((const char *)SerialNumString,SerialNumTokens,"SerialNum",SerialNum,jsonstat);
				sprintf(ClientID,"%s_Hard",SerialNum);
				sprintf(SubTopic,"%s_Con",SerialNum);
				sprintf(PubTopic,"%s_Info",SerialNum);
			//	printf("\n MD5 key for Pass \"%s\" = %s",ddnspass,MD5ddnspass);
				HardwareMainInit();
				SysMainStart();
			}
		}
	}

    vTaskDelete(NULL);
}
void DiagTask(void *pvParameters)
{
	gpio_enable(DiagPin,GPIO_OUTPUT);
	while(1)
	{
		gpio_write(DiagPin,0);
		SysDelayMs(100);
		gpio_write(DiagPin,1);
		SysDelayMs(DiagLedDur);
	}
}

void HardwareMainInit(void)
{
	gpio_enable(StartRelay,GPIO_OUTPUT);
	gpio_enable(StopRelay,GPIO_OUTPUT);

	gpio_enable(MotStatPin,GPIO_INPUT);
	gpio_enable(PhAPin,GPIO_INPUT);
	gpio_enable(PhBPin,GPIO_INPUT);
	gpio_enable(PhCPin,GPIO_INPUT);

	MStatus = false;
	PhA = false;
	PhB = false;
	PhC = false;

	MStat = PhAStat = PhBStat = PhCStat =0;
	PwrStatCnt = 0;

    /* stop both timers and mask their interrupts as a precaution */
    timer_set_interrupts(FRC1, false);
    timer_set_run(FRC1, false);

    _xt_isr_attach(INUM_TIMER_FRC1, PwrStatRead, NULL);

    timer_set_frequency(FRC1, freq_frc1);

    /* unmask interrupts and start timers */
        timer_set_interrupts(FRC1, true);
        timer_set_run(FRC1, true);
}

void PwrStatRead(void *pvParameters)
{
		MStat += gpio_read(MotStatPin);
		PhAStat += gpio_read(PhAPin);
		PhBStat += gpio_read(PhBPin);
		PhCStat += gpio_read(PhCPin);

		PwrStatCnt++;
		if(PwrStatCnt >25)
		{
			MStatusP2 = MStatusP1;
			MStatusP1 = MStatus;
			PhAP  = PhA;
			PhBP  = PhB;
			PhCP  = PhC;
			MStatus = (MStat<20)?true:false;
			PhA = (PhAStat<20)?true:false;
			PhB = (PhBStat<20)?true:false;
			PhC = (PhCStat<20)?true:false;

			PwrStatCnt = MStat = PhAStat = PhBStat = PhCStat = 0;
			//if any of the phase fails and the Motor was on then stop sequence is initiated.
			if((PhA==false)||(PhB==false)||(PhC==false))
			{
				if((MStatusP1 == true) || (MStatusP2 == true))
				{
					gpio_write(StopRelay,1);
					xTaskNotifyGive(xHandleClrRlys);
				}
			}
		}
}

void SysMainStart(void)
{
	struct sdk_station_config config ={};
	HardwareMainInit();
	MotTmOutCntr = 0;	//Motor time out counter
	OnbyApp		= false;	//Motor is not switched on by App
	strcpy((char *)config.ssid,(const char *)APName);
	strcpy((char *)config.password,(const char *)APPass);

	/* required to call wifi_set_opmode before station_set_config */
	sdk_wifi_set_opmode(STATION_MODE);
	sdk_wifi_station_set_config(&config);
	sdk_wifi_station_connect();

	while(netif_is_up(netif_default)==0)		//wait for Network to get connect
		SysDelayMs(2000);

	DiagLedDur = 1000;		//Change Blink duration if network is connected.
	xTaskCreate(&ClearRelays,"Clear Relays..",128, NULL , tskIDLE_PRIORITY , &xHandleClrRlys);
//	xTaskCreate(&SOCKET_SERVER_Start,"Socket ServerStart", 256,(void *)0,2,NULL);
//	xTaskCreate(&http_get_task, "get_task", 1024, NULL, 3, NULL);
	xTaskCreate(&MqttTask,"MQTT Client Start", 2048,NULL,2,NULL);
	xTaskCreate(&SafeStopMotor,"Motor Safe Stop",256,NULL,4,NULL);

}

void SysSetupStart(void)
{
	struct ip_info ap_ip;
	struct sdk_softap_config ap_config = {};
	ip4_addr_t first_client_ip;

	strcpy((char * restrict)ap_config.ssid,(char * restrict)AP_NAME);
	strcpy((char * restrict)ap_config.password,(char * restrict)AP_PASS);
	ap_config.ssid_len = strlen(AP_NAME);
	ap_config.channel  =  5;
	ap_config.authmode = AUTH_OPEN;
	ap_config.ssid_hidden = false;
	ap_config.max_connection = 4;
	ap_config.beacon_interval = 255;

	sdk_wifi_set_opmode(SOFTAP_MODE);
	/* required to call wifi_set_opmode before station_set_config */
	if(sdk_wifi_softap_set_config(&ap_config)==true)
			printf("\nSoftAP is successfully configured..");
		else
			printf("\nFailed to configure SoftAP...");

	IP4_ADDR(&ap_ip.ip, 192, 168, 1, 1);
	IP4_ADDR(&ap_ip.gw, 0, 0, 0, 0);
	IP4_ADDR(&ap_ip.netmask, 255, 255, 255, 0);
	sdk_wifi_set_ip_info(1, &ap_ip);

	IP4_ADDR(&first_client_ip, 192,168,1,2);
    dhcpserver_start(&first_client_ip, 4);

	HardwareMainInit();
	xTaskCreate(&ClearRelays,"Clear Relays..",128, NULL , tskIDLE_PRIORITY , &xHandleClrRlys);
	xTaskCreate(&SOCKET_SERVER_Start,"Socket ServerStart", 256,(void *)1,2,NULL);
	strcpy(SysPass,"password");

}
