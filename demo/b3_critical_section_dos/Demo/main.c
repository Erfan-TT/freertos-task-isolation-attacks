/*
 * Critical-Section DoS - freezing a whole multi-task RTOS from one low task.
 *
 * A realistic system runs several tasks at different priorities: a fast
 * motor-control loop, an ADC sampling task, and a communications task. A single
 * compromised task - even the LOWEST-priority one - enters a critical section
 * with taskENTER_CRITICAL() and never leaves. That masks the SysTick interrupt
 * that drives the scheduler, so no context switch can ever happen again: every
 * task, from the highest-priority control loop down to Idle, freezes forever.
 *
 * Two lines brick the entire device - and task priority gives no protection,
 * because a critical section outranks every priority level.
 */

#include "FreeRTOS.h"
#include "task.h"

#include "uart.h"

/* Priority ladder (higher number = higher priority). */
#define PRIO_MOTOR    ( tskIDLE_PRIORITY + 4 )   /* real-time motor control loop */
#define PRIO_ADC      ( tskIDLE_PRIORITY + 3 )   /* samples the ADC              */
#define PRIO_COMM     ( tskIDLE_PRIORITY + 2 )   /* sends telemetry              */
#define PRIO_ROGUE    ( tskIDLE_PRIORITY + 1 )   /* compromised - LOWEST of all  */

void motor_task(void *pvParameters);
void adc_task(void *pvParameters);
void comm_task(void *pvParameters);
void rogue_task(void *pvParameters);

int main(int argc, char **argv)
{
    (void) argc;
    (void) argv;

    UART_init();
    UART_printf("=== Critical-Section DoS on a multi-priority RTOS ===\n");

    /* Three normal tasks, each at a different priority. */
    xTaskCreate(motor_task, "Motor", configMINIMAL_STACK_SIZE, NULL, PRIO_MOTOR, NULL);
    xTaskCreate(adc_task,   "Adc",   configMINIMAL_STACK_SIZE, NULL, PRIO_ADC,   NULL);
    xTaskCreate(comm_task,  "Comm",  configMINIMAL_STACK_SIZE, NULL, PRIO_COMM,  NULL);

    /* The compromised task - deliberately the LOWEST priority of all. */
    xTaskCreate(rogue_task, "Rogue", configMINIMAL_STACK_SIZE, NULL, PRIO_ROGUE, NULL);

    vTaskStartScheduler();

    for ( ;; );
}

/* ---- Task 1: highest-priority real-time motor control loop. ---- */
void motor_task(void *pvParameters)
{
    (void) pvParameters;

    for ( ;; )
    {
        UART_printf("  [Motor p4] control loop tick\n");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* ---- Task 2: medium-priority ADC sampling task. ---- */
void adc_task(void *pvParameters)
{
    (void) pvParameters;

    for ( ;; )
    {
        UART_printf("  [Adc   p3] sampling channels\n");
        vTaskDelay(pdMS_TO_TICKS(900));
    }
}

/* ---- Task 3: low-priority telemetry / comms task. ---- */
void comm_task(void *pvParameters)
{
    (void) pvParameters;

    for ( ;; )
    {
        UART_printf("  [Comm  p2] sending telemetry\n");
        vTaskDelay(pdMS_TO_TICKS(1300));
    }
}

/* ---- The rogue task: the LOWEST-priority task freezes everyone above it. ---- */
void rogue_task(void *pvParameters)
{
    (void) pvParameters;

    vTaskDelay(pdMS_TO_TICKS(3000));   /* let the system run normally first */

    UART_printf("\n[Rogue p1] (the LOWEST-priority task) entering a critical section...\n");
    UART_printf("[Rogue p1] masking SysTick -> scheduler stops -> ALL tasks freeze.\n");

    taskENTER_CRITICAL();   /* masks interrupts (incl. SysTick) + suspends preemption */

    for ( ;; )
    {
        /* Never return. Even the priority-4 motor loop never runs again.
         * Nothing prints from here on - the silence is the proof.        */
    }
}
