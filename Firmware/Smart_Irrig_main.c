/*Program to make HTTP Requests and a Raw Socket server
 *
 * Developed G.V.Raghavendra Prasad
 * 			IoTeky
 * 			Date: 01-Dec-17
 */


#include "SysInit.h"

int SysDebugOn = 0;
int DiagLedDur	= 250;
void WaitForConnect(void *pvParameters)
{
	do
	{
		printf("\n DHCP running....");
		vTaskDelay(1000 / portTICK_PERIOD_MS);
	}while(netif_is_up(netif_default)==0);
	printf("\n%s",ip6addr_ntoa(netif_ip6_addr(netif_default,0)));
	printf("\n%s",ip6addr_ntoa(netif_ip6_addr(netif_default,1)));
	vTaskDelete(NULL);
}

void user_init( void )
{
	xTaskCreate(&SysStart,"System Startup...",4096,NULL,1,NULL);
	xTaskCreate(&DiagTask,"Diagnostic Task",128,NULL,tskIDLE_PRIORITY,NULL);
}
