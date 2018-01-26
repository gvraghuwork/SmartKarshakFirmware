/*
 * ReqProc.c
 *
 *  Created on: Dec 7, 2017
 *      Author: Raghu
 *
 *      functions to process the incoming requests
 */

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <FreeRTOS.h>
#include <task.h>

#include "SysInit.h"
#include "jsmn.h"
#include "ReqProc.h"

jsmn_parser jparse;
jsmntok_t jtokens[50]; /* We expect no more than 128 tokens */
char jsonObjVal[25];
int16_t	MotTmOutCntr;	//Motor timout counter.
bool OnbyApp;

void ClearRelays(void *pvParameters)
{
	while(1)
	{
	vTaskDelay(RelayOnTime / portTICK_PERIOD_MS);
	gpio_write(StartRelay,0);
	gpio_write(StopRelay,0);
	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	}
}

void SafeStopMotor(void *pvParameters)
{
	while(1)
	{
		MotTmOutCntr++;
		if(MotTmOutCntr>720)	//The Motor is not attended for One Hour
		{
			if((MStatus == true) && (OnbyApp == true))  //Motor is on and turned on by App.
			{
			gpio_write(StopRelay,1);
			xTaskNotifyGive(xHandleClrRlys);
			printf("\nMotor is turned Off as it is not attended by the App....");
			OnbyApp = false;
			}
			MotTmOutCntr=0;
		}
		SysDelayMs(5000);
	}
}
void ReqProc(char *rcv_buf,char *send_buf, int len)
{
	int r;
	jsmn_init(&jparse);	//initialize the JSON Object
	r = jsmn_parse(&jparse, rcv_buf, len,jtokens,sizeof(jtokens)/sizeof(jtokens[0]));

	if( (r<1) || jtokens[0].type != JSMN_OBJECT)
	{
	     strcpy(send_buf,"ERROR");
	}
	else
	{
	  	//check for request type
	   	if(jsonget(rcv_buf,jtokens,"ReqType",jsonObjVal,r)!=-1)  //if the ReqType exists in
	   	{
	   		if(strcmp(jsonObjVal,"Status")==0)
	   		{
	   			if((jsonget(rcv_buf,jtokens,"StatPass",jsonObjVal,r)!=-1)&&
	       					(strcmp(jsonObjVal,StatPass)==0))
	   			{
	   				strcpy(send_buf,"{ \"ReqResp\":\"Status\"");
	   				MStatus?strcat(send_buf,",\"MotStatus\":\"On\""):
	   						strcat(send_buf,",\"MotStatus\":\"Off\"");
	   				PhA?strcat(send_buf,",\"PhA\":\"On\""):
	        				strcat(send_buf,",\"PhA\":\"Off\"");
	        		PhB?strcat(send_buf,",\"PhB\":\"On\""):
	        				 strcat(send_buf,",\"PhB\":\"Off\"");
	        		PhC?strcat(send_buf,",\"PhC\":\"On\""):
	        				  strcat(send_buf,",\"PhC\":\"Off\"");
	        		strcat(send_buf,"}");
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}
	        }
	        else if(strcmp(jsonObjVal,"Control")==0)
	        {
	        	if((jsonget(rcv_buf,jtokens,"ConPass",jsonObjVal,r)!=-1)&&
	        				(strcmp(jsonObjVal,ConPass)==0))
	        	{
	        		if(jsonget(rcv_buf,jtokens,"OnOff",jsonObjVal,r)!=-1)
	        		{
	        			strcpy(send_buf,"{ \"ReqResp\":\"Control\"");
	        			if(strcmp(jsonObjVal,"On")==0)
	        			{
	        				if((MStatus == false) && (PhA == true) && (PhB == true) && (PhC == true))
	        				{
	        					strcat(send_buf,",\"MotStatus\":\"Updating\"");
	        					MotTmOutCntr = 0;		//it will be reset while starting the Motor.
	        					OnbyApp = true;		//Motor is turned on App
	        					gpio_write(StartRelay,1);
	        					xTaskNotifyGive(xHandleClrRlys);
	        				}
	        				else
	        				{
	        					MStatus?strcat(send_buf,",\"MotStatus\":\"On\""):
	        						    strcat(send_buf,",\"MotStatus\":\"Off\"");
	        				}
		        			PhA?strcat(send_buf,",\"PhA\":\"On\""):
		        				strcat(send_buf,",\"PhA\":\"Off\"");
		        			PhB?strcat(send_buf,",\"PhB\":\"On\""):
		        				strcat(send_buf,",\"PhB\":\"Off\"");
		        			PhC?strcat(send_buf,",\"PhC\":\"On\""):
		        				strcat(send_buf,",\"PhC\":\"Off\"");
		        			strcat(send_buf,"}");

	        			}
	        			else if (strcmp(jsonObjVal,"Off")==0)
	        			{
	        				gpio_write(StopRelay,1);
	        				xTaskNotifyGive(xHandleClrRlys);
	        				if(MStatus == true)
	        				{
	        					OnbyApp = false;
	        					strcat(send_buf,",\"MotStatus\":\"Updating\"");
	        				}
	        				else
	        					strcat(send_buf,",\"MotStatus\":\"Off\"");

		        			PhA?strcat(send_buf,",\"PhA\":\"On\""):
		        				strcat(send_buf,",\"PhA\":\"Off\"");
		        			PhB?strcat(send_buf,",\"PhB\":\"On\""):
		        				strcat(send_buf,",\"PhB\":\"Off\"");
		        			PhC?strcat(send_buf,",\"PhC\":\"On\""):
		        				strcat(send_buf,",\"PhC\":\"Off\"");
		        			strcat(send_buf,"}");
	        			}
	        			else
	        			{
	        				strcpy(send_buf,"Unknown Control Request");
	        			}

	        		}
	        		else
	        		{
	        			strcpy(send_buf,"Unknown Control Operation");
	        		}
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}

	        }//End of Control Request
	        else if(strcmp(jsonObjVal,"Update")==0)
	        {
	        	if((jsonget(rcv_buf,jtokens,"SysPass",jsonObjVal,r)!=-1)
	        			||(strcmp(jsonObjVal,SysPass)==0))
	        	{
	        		if((jsonget(rcv_buf,jtokens,"SysUser",SysUser,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"SysNewPass",SysPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"APName",APName,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"APPass",APPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"TCPPortNum",TCPPortNum,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"StatPass",StatPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ConPass",ConPass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ddnsserver",ddnsserver,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"PrimDomain",PrimDomain,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"SecDomain",SecDomain,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ddnsuser",ddnsuser,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ddnspass",ddnspass,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"ipgetURL",ipgetURL,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"DnsUpdateInterval",DnsUpdateInterval,r)==-1)
	        			||(jsonget(rcv_buf,jtokens,"IpUpdateURL",IpUpdateURL,r)==-1)
						)
	        		{

	        			/*strcat(send_buf,"SysPass");strcat(send_buf,"\" : \"");	strcat(send_buf,SysPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,"StatPass");strcat(send_buf,"\" : \"");	strcat(send_buf,StatPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,"ConPass");strcat(send_buf,"\" : \"");	strcat(send_buf,ConPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,"APName");strcat(send_buf,"\" : \"");	strcat(send_buf,APName);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,"APPass");strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");

	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
	        			strcat(send_buf,APName);strcat(send_buf,"\" : \"");	strcat(send_buf,APPass);strcat(send_buf,"\" , \"");
		*/
	        			strcpy(send_buf,"Insufficient Configuration Data");
	        	//		SysDelayMs(500);
	        	//		printf("Data Received : \n%s",rcv_buf);
	        			SysDelayMs(500);
	        	//		SysDelayMs(500);
	        		}
	        		else
	        		{
	        			strcpy(send_buf,"{ \"");strcat(send_buf,"ReqResp");strcat(send_buf,"\" : \"");strcat(send_buf,"Update");strcat(send_buf,"\" ," );
	        			//strcpy(send_buf,"{ \"");strcat(send_buf,"SysUser");strcat(send_buf,"\" : \"");strcat(send_buf,SysUser);strcat(send_buf,"\" ," );
	        			STRCAT(send_buf,"SysUser",SysUser,",");
	        			STRCAT(send_buf,"SysPass",SysPass,",");
	        			STRCAT(send_buf,"StatPass",StatPass,",");
	        			STRCAT(send_buf,"ConPass",ConPass,",");
	        			STRCAT(send_buf,"APName",APName,",");
	        			STRCAT(send_buf,"APPass",APPass,",");
	        			STRCAT(send_buf,"TCPPortNum",TCPPortNum,",");
	        			STRCAT(send_buf,"ddnsserver",ddnsserver,",");
	        			STRCAT(send_buf,"IpUpdateURL",IpUpdateURL,",");
	        			STRCAT(send_buf,"PrimDomain",PrimDomain,",");
	        			STRCAT(send_buf,"SecDomain",SecDomain,",");
	        			STRCAT(send_buf,"ddnsuser",ddnsuser,",");
	        			STRCAT(send_buf,"ddnspass",ddnspass,",");
	        			STRCAT(send_buf,"ipgetURL",ipgetURL,",");
	        			STRCAT(send_buf,"DnsUpdateInterval",DnsUpdateInterval," } ");

	        			printf("\nNew System Configuration = %s",send_buf);
	        			spiflash_write(DataStartAddr,(uint8_t *)send_buf,strlen(send_buf));
	        			printf("\n New configuration is updated...");
	        			printf("\n System is restarting......");
	        			SysDelayMs(1000);
	        			sdk_system_restart();
	        		}
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}

	        }//End of Update Request
	        else if(strcmp(jsonObjVal,"SysInfo")==0)//System Info Request
	        {
	        	if((jsonget(rcv_buf,jtokens,"StatPass",jsonObjVal,r)!=-1)&&
   					(strcmp(jsonObjVal,StatPass)==0))
	        	{
	        		//send system information value
	        		strcpy(send_buf,"{ \"ReqResp\":\"SysInfo\"");
	        		STRCAT(send_buf,"HWVer",HWVER,",");
	        		STRCAT(send_buf,"FWVer",FWVER,",");
	        		STRCAT(send_buf,"SerialNum",SerialNum,"}");
	        	}
	        	else
	        	{
	        		strcpy(send_buf,"Password Error");
	        	}

	        }
	        else
	        {
	        	strcpy(send_buf,"Unknown Request");
	         }
	   }
	   else
	   {
	        strcpy(send_buf,"Invalid Request");
	   }
}
}
