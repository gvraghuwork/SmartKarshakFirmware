/*
 * MqttClient.c
 *
 *  Created on: Jul 30, 2018
 *      Author: G.V.R. prasad
 */

#include "SysInit.h"
#include <paho_mqtt_c/MQTTESP8266.h>
#include <paho_mqtt_c/MQTTClient.h>

#include <semphr.h>

char rcv_buffer[BufSize];
char send_buffer[BufSize];
char mqtt_buffer[BufSize];
char mqtt_rcvBuf[BufSize];

struct mqtt_network network;
mqtt_client_t client = mqtt_client_default;
mqtt_packet_connect_data_t mqttdata = mqtt_packet_connect_data_initializer;

char PubMsgStatus;

static void  MqttTopicReceived(mqtt_message_data_t *md)
{
	int i,ret = 0;
	mqtt_message_t *message = md->message;
	if(SysDebugOn==1)
		printf("\n Topic Message received = \n %s",(char *)message->payload);
	for(i=0;i<message->payloadlen;i++)
		rcv_buffer[i] = ((char *)(message->payload))[i];	//Read the complete message
//	while(PubMsgStatus)	//wait until previous message to be published
//		SysDelayMs(100);
	if(PubMsgStatus==0){
		bzero(send_buffer,BufSize);
		ReqProc(rcv_buffer,send_buffer,i);
		PubMsgStatus = 1;
	}
	/*i = 0;
    do			//count number of characters in the buffer
    {
    	i++;
    }while(send_buffer[i]!=0);
	if(SysDebugOn==1)
		printf("\nSending Status ....");

	message->payload = send_buffer;
	message->payloadlen = i;
	message->dup = 0;
	message->qos = MQTT_QOS1;
	message->retained = 0;
	if(SysDebugOn==1)
		printf("\n Publishing message : \n %s",(char *)message->payload);
	ret = mqtt_publish(&client,PubTopic,message);
*/


}

void MqttTask(void *pvParameters)
{
	int ret = 0;
	PubMsgStatus = 0;
	mqtt_network_new(&network);
	while(1)
	{
		while(sdk_wifi_station_get_connect_status()!=STATION_GOT_IP)
		{
			DiagLedDur = 500;
			SysDelayMs(3000);
		}
		if(SysDebugOn == 1)
			printf("(Re)connecting to MQTT server %s ... ",MqttServer);
        ret = mqtt_network_connect(&network,MqttServer,MQTT_PORT);
        if( ret )
        {
            DiagLedDur = 1000;
        	if(SysDebugOn==1)
            	printf("error: %d\n\r", ret);
            taskYIELD();
            SysDelayMs(2000);
            continue;
        }
        if(SysDebugOn==1)
           	printf("\nConnected to MQTT Server");
        DiagLedDur = 2000;
        mqtt_client_new(&client,&network,5000,(unsigned char *)mqtt_buffer,BufSize,
        									(unsigned char *)mqtt_rcvBuf,BufSize);

        mqttdata.willFlag       = 0;
        mqttdata.MQTTVersion    = 3;
        mqttdata.clientID.cstring   = ClientID;
        mqttdata.username.cstring   = MqttUserName;
        mqttdata.password.cstring   = MqttUserPass;
        mqttdata.keepAliveInterval  = 60;
        mqttdata.cleansession   = 0;
        if(SysDebugOn==1)
        	printf("\nSend MQTT Connect....");
        ret = mqtt_connect(&client, &mqttdata);

        if(ret)
        {
            DiagLedDur = 2000;
        	if(SysDebugOn==1)
            	printf("error in connection: %d\n\r", ret);
            mqtt_network_disconnect(&network);
            taskYIELD();
            SysDelayMs(2000);
            continue;
        }
        if(SysDebugOn==1)
        	printf("Connected Successfully");
        DiagLedDur = 5000;
        mqtt_subscribe(&client,SubTopic,MQTT_QOS1,MqttTopicReceived);

        DiagLedDur = 10000;
        while(1)
        {
        	if(PubMsgStatus==1)
        	{
        		mqtt_message_t message;
        		int i = 0;
        		do			//count number of characters in the buffer
        		    {
        		    	i++;
        		    }while(send_buffer[i]!=0);
        		message.payload = send_buffer;
        		message.payloadlen = i;
        		message.dup = 0;
        		message.qos = MQTT_QOS1;
        		message.retained = 0;
        		if(SysDebugOn==1)
        			printf("\n Publishing message : \n %s",(char *)message.payload);
        		ret = mqtt_publish(&client,PubTopic,&message);
                if (ret != MQTT_SUCCESS )
                   	if(SysDebugOn==1)
                		printf("\nFailed to Publish message" );
                PubMsgStatus = 0;
                }

        	ret = mqtt_yield(&client,1000);
        	if(ret == MQTT_DISCONNECTED)
        	{
        		DiagLedDur = 1000;
        		break;
        	}
        }
	if(SysDebugOn== 1)
		printf("\nConnection Dropped, request restarted....");
	mqtt_network_disconnect(&network);
	taskYIELD();
	SysDelayMs(30000);
	}//End of Main While Loop
}
