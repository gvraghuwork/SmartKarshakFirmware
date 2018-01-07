/*
 * SocketListen.c
 *
 *  Created on: Dec 1, 2017
 *      Author: Raghu
 */

#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "SysInit.h"

#include <espressif/esp_common.h>
#include <esp8266.h>
#include <esp/uart.h>
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include <lwip/api.h>

#include "tcp.h"
#include "netif.h"

#include "ReqProc.h"

#define		BufSize			1024

struct tcp_pcb *tcp_pcb;

char tcp_rcv_buffer[BufSize];
char tcp_send_buffer[BufSize];

extern int16_t	MotTmOutCntr;		//Motor Timout counter

static void close_conn (struct tcp_pcb *pcb )
{
	tcp_arg(pcb, NULL);
    tcp_sent(pcb, NULL);
    tcp_recv(pcb, NULL);
    tcp_close(pcb);
    bzero(tcp_send_buffer,BufSize);
    bzero(tcp_rcv_buffer,BufSize);
}
static err_t echo_recv( void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err )
{
    int i;
    int len;
    char *pc;

    if ( err == ERR_OK && p != NULL )
    {
        tcp_recved( pcb, p->tot_len );
        pc = (char *)p->payload;
        len =p->tot_len;

        for( i=0; i<len; i++ )
        {
            tcp_rcv_buffer[i] = pc[i];
        }
        tcp_rcv_buffer[i] = 0;
        if(SysDebugOn == 1)
        	printf("\n%s",tcp_rcv_buffer);

        pbuf_free(p);

        ReqProc(tcp_rcv_buffer,tcp_send_buffer,len);
        do			//count number of characters in the buffer
        {
        	i++;
        }while(tcp_send_buffer[i]!=0);

   		tcp_write(pcb,tcp_send_buffer,i,0);
        tcp_sent(pcb, NULL);
        close_conn( pcb );
     }
    else
    {
        pbuf_free( p );
    }

    if( err == ERR_OK && p == NULL )
    {
        close_conn( pcb );
    }

    return ERR_OK;
}
static err_t echo_accept(void *arg, struct tcp_pcb *pcb, err_t err )
{
    LWIP_UNUSED_ARG( arg );
    LWIP_UNUSED_ARG( err );
    printf("\nNew Connection Request.....");
    MotTmOutCntr = 0;		//it will be reset when ever new request comes.
    tcp_setprio( pcb, TCP_PRIO_MIN );
    tcp_recv( pcb, echo_recv );
    tcp_err( pcb, NULL );
    tcp_poll( pcb, NULL, 4 );
    return ERR_OK;
}
void SOCKET_SERVER_Start (void *pvParameters )
{
	tcp_pcb = tcp_new();
	if((uint8_t *)pvParameters == 0)
	{
		do
		{
			printf("\n IPv6 Network Slot 0 State = 0x%x ",netif_ip6_addr_state(netif_default,0));
			printf("\n IPv6 Network Slot 1 State = 0x%x ",netif_ip6_addr_state(netif_default,1));
			SysDelayMs(2000);
		}while((netif_ip6_addr_state(netif_default,0)!=0x30)||
			(netif_ip6_addr_state(netif_default,1)!=0x30));
		tcp_bind(tcp_pcb,netif_ip_addr6(netif_default,1), TCPportNum);
	}
	if((uint8_t *)pvParameters == 1)
	{
		tcp_bind(tcp_pcb,IP4_ADDR_ANY, 8080);
	}
	tcp_pcb = tcp_listen( tcp_pcb );
	tcp_accept( tcp_pcb, echo_accept );
	vTaskDelete(NULL);


}


