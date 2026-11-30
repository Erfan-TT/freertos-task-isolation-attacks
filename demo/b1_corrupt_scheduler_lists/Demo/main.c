/*
Manipulating the ready list of the scheduler
*/ 

#include "FreeRTOS.h"
#include "task.h"
#include "list.h"
#include "uart.h"
#include <stdio.h>
#include <string.h>

#define mainTASK_PRIORITY    ( tskIDLE_PRIORITY + 2 )

void vAttackerTask(void *pvParameters);
void vVictimTask(void *pvParameters);
void dumpTCB(uint32_t* TCB);

int main(int argc, char **argv){

	(void) argc;
	(void) argv;

    UART_init();

	xTaskCreate(
		vAttackerTask,
		"Attacker",
		300,
		NULL,
		mainTASK_PRIORITY,
		NULL
	);

	xTaskCreate(
		vVictimTask,
		"Victim",
		300,
		NULL,
		mainTASK_PRIORITY,
		NULL
	);

	vTaskStartScheduler();

    for( ; ; );
}

/* Task Functions */
void vAttackerTask(void *pvParameters) {

	(void) pvParameters;

	uint32_t* currentTaskHandle = (uint32_t *) xTaskGetCurrentTaskHandle();
	uint32_t nextTaskAddr = 0;

	UART_printf("Attacker Handle: ");
	UART_print_hex((uint32_t) currentTaskHandle);
	UART_printf("\n");

	for (;;) {

		TickType_t start = xTaskGetTickCount();

		nextTaskAddr = currentTaskHandle[2];
		UART_printf("pxNext is found as ");
		UART_print_hex((uint32_t) nextTaskAddr);
		UART_printf(".\n");

		while (xTaskGetTickCount() - start < 5)
    	{
			// change the pxNext with pvOwner + 4
			// the scheduler will pick this task again
			currentTaskHandle[2] = (uint32_t) currentTaskHandle[4] + 4;

			// main work done by the attacker task
    	}
		
		UART_printf("\n");

        UART_printf("Hello, World from the Attacker!\n");

		UART_printf("Attacker is done with its task.\n");

		// fix the list before delay so that
		// the scheduler does not pick this task again
		currentTaskHandle[2] = nextTaskAddr;
		UART_printf("pxNext is restored again as ");
		UART_print_hex((uint32_t) nextTaskAddr);
		UART_printf(".\n");

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vVictimTask(void *pvParameters) {

	(void) pvParameters;

	uint32_t* currentTaskHandle = (uint32_t *) xTaskGetCurrentTaskHandle();
	uint32_t* idleTaskHandle = (uint32_t *) xTaskGetIdleTaskHandle();

	UART_printf("Victim Handle: ");
	UART_print_hex((uint32_t) currentTaskHandle);
	UART_printf("\n");

    for (;;) {

		TickType_t start = xTaskGetTickCount();

		// busy wait for 30 ticks (30 ms)
		while (xTaskGetTickCount() - start < 5)
    	{
			// main work done by task 2
    	}

        UART_printf("Hello, World from the Victim!\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void dumpTCB(uint32_t* TCB)
{
		UART_printf("\n0 topOfStack:\t ");
		UART_print_hex(TCB[0]);

		UART_printf("\n1 listItem:\t ");
		UART_print_hex(TCB[1]);
		
		UART_printf("\n2 pxNext:\t");
		UART_print_hex(TCB[2]);
		
		UART_printf("\n3 pxPrev:\t");
		UART_print_hex(TCB[3]);

		UART_printf("\n4 pxOwner:\t");
		UART_print_hex(TCB[4]);
		
		UART_printf("\n5 pvContainer:\t");
		UART_print_hex(TCB[5]);

		UART_printf("\n\n");
}

void myTraceTaskSwitch(void)
{
    printf("[%lu] %s\n", xTaskGetTickCount(), pcTaskGetName(NULL));
}

int _write(int file, char *ptr, int len)
{
    for(int i = 0; i < len; i++)
    {
        UART0_DATA = ptr[i];
    }

    return len;
}