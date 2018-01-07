/*
 * Echo.c
 *
 *  Created on: Dec 1, 2017
 *      Author: Raghu
 */
#include "SysInit.h"

#include <espressif/esp_common.h>
#include <esp8266.h>
#include <esp/uart.h>

#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <FreeRTOS.h>
#include <task.h>
#include <ssid_config.h>

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include "lwip/netdb.h"
#include "lwip/dns.h"


//#define WEB_SERVER ddnsserver
#define WEB_PORT 80

//uint8_t url_req[256];
char http_get_req[512];

void http_get_task(void *pvParameters)
{
    int successes = 0, failures = 0;
    if(SysDebugOn == 1)
		printf("HTTP get task starting...\r\n");

    while(1) {
        const struct addrinfo hints = {
            .ai_family = AF_INET6,
            .ai_socktype = SOCK_STREAM,
        };
        struct addrinfo *res;
        bzero(http_get_req,512); //clear garbage
        if(SysDebugOn == 1)
        	printf("Running DNS lookup for %s...\r\n", ddnsserver);

        int err = getaddrinfo(ddnsserver, "80", &hints, &res);

        if (err != 0 || res == NULL) {
			if(SysDebugOn == 1)
				printf("DNS lookup failed err=%d res=%p\r\n", err, res);

            if(res)
                freeaddrinfo(res);
            SysDelayMs(1000);
            failures++;
            DiagLedDur = 1000;
            continue;
        }

#if LWIP_IPV6
        {
            struct netif *netif = sdk_system_get_netif(0);
            int i;
            for (i = 0; i < LWIP_IPV6_NUM_ADDRESSES; i++) {
				if(SysDebugOn == 1)
					printf("  ip6 %d state %x\n", i, netif_ip6_addr_state(netif, i));
				if (!ip6_addr_isinvalid(netif_ip6_addr_state(netif, i)))
                {
					if(SysDebugOn == 1)
						printf("  ip6 addr %d = %s\n", i, ip6addr_ntoa(netif_ip6_addr(netif, i)));

                }
            }
        }
#endif

        struct sockaddr *sa = res->ai_addr;
        if (sa->sa_family == AF_INET) {
			if(SysDebugOn == 1)
				printf("DNS lookup succeeded. IP=%s\r\n", inet_ntoa(((struct sockaddr_in *)sa)->sin_addr));

        }
#if LWIP_IPV6
        if (sa->sa_family == AF_INET6) {
			if(SysDebugOn == 1)
				printf("DNS lookup succeeded. IP=%s\r\n", inet6_ntoa(((struct sockaddr_in6 *)sa)->sin6_addr));
			//	DiagLedDur = 2000;

        }
#endif

        int s = socket(res->ai_family, res->ai_socktype, 0);
        if(s < 0) {
			if(SysDebugOn == 1)
			{
				printf("\n Socket failure number = %d",s);
				printf("... Failed to allocate socket.\r\n");
			}
			freeaddrinfo(res);
            vTaskDelay(1000 / portTICK_PERIOD_MS);
            failures++;
            continue;
        }
		if(SysDebugOn == 1)
			printf("... allocated socket\r\n");

        if(connect(s, res->ai_addr, res->ai_addrlen) != 0) {
            close(s);
            freeaddrinfo(res);
			if(SysDebugOn == 1)
				printf("... socket connect failed.\r\n");
			vTaskDelay(4000 / portTICK_PERIOD_MS);
            failures++;
            DiagLedDur = 2000;
            continue;
        }
		if(SysDebugOn == 1)
			printf("... connected\r\n");
		freeaddrinfo(res);
        strcat(http_get_req,"GET ");
   //     strcat(http_get_req,"http://api.dynu.com/nic/update?hostname=");
        strcat(http_get_req,"http://");
        strcat(http_get_req,ddnsserver);
        strcat(http_get_req,"/nic/update?hostname=");
//        strcat(http_get_req,"srelectronicslab1.ddnsfree.com");
        strcat(http_get_req,SecDomain);
        strcat(http_get_req,".");
        strcat(http_get_req,PrimDomain);
        strcat(http_get_req,"&myipv6=");
        strcat(http_get_req,ip6addr_ntoa(netif_ip6_addr(netif_default,1)));
        //strcat(http_get_req,"&password=74f09ce9265edcdbcec9f79e79708d30");
        strcat(http_get_req,"&password=");
        strcat(http_get_req,MD5ddnspass);
        strcat(http_get_req," HTTP/1.1\r\n");
        //strcat(http_get_req,"Host: "WEB_SERVER"\r\n");
        strcat(http_get_req,"Host: ");
        strcat(http_get_req,ddnsserver);
        strcat(http_get_req,"\r\n");
        strcat(http_get_req,"User-Agent: Smart Irrigation/0.1 IoTeky\r\n"
                			"Connection: close\r\n"
                			"\r\n");
#if 0
        const char *req =
            "GET "url_req" HTTP/1.1\r\n"
            "Host: "WEB_SERVER"\r\n"
            "User-Agent: esp-open-rtos/0.1 esp8266\r\n"
            "Connection: close\r\n"
            "\r\n";
#endif
        if (write(s, http_get_req, strlen(http_get_req)) < 0) {
			if(SysDebugOn == 1)
				printf("... socket send failed\r\n");
			close(s);
            vTaskDelay(4000 / portTICK_PERIOD_MS);
            failures++;
            DiagLedDur = 3000;
            continue;
        }
		if(SysDebugOn == 1)
			printf("... socket send success\r\n");
		static char recv_buf[128];
        int r;
        do {
            bzero(recv_buf, 128);
            r = read(s, recv_buf, 127);
            if(r > 0) {
                printf("%s", recv_buf);
            }
        } while(r > 0);
		if(SysDebugOn == 1)
			printf("... done reading from socket. Last read return=%d errno=%d\r\n", r, errno);
		if(r != 0)
            failures++;
        else
        {
            successes++;
            DiagLedDur = 10000;
        }
        close(s);
        printf("successes = %d failures = %d\r\n", successes, failures);
        for(int countdown = 10; countdown >= 0; countdown--) {
            printf("%d... ", countdown);
            vTaskDelay(DnsupdateInterval / portTICK_PERIOD_MS);
        }
		if(SysDebugOn == 1)
			printf("\r\nStarting again!\r\n");
	}
}
