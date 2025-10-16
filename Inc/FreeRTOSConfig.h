#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* --------------------------------------------------------------------------
 * FreeRTOSConfig.h para STM32F302RB (Cortex-M4F)
 * - Tick: SysTick
 * - FPU: habilitada
 * - Prioridades NVIC: usa __NVIC_PRIO_BITS do CMSIS (STM32F3 normalmente = 4)
 * - Ajuste TOTAL_HEAP_SIZE conforme sua RAM disponível
 * -------------------------------------------------------------------------- */

#include <stdint.h>

/* Se o CMSIS já define __NVIC_PRIO_BITS, use-o; caso contrário, force 4 */
#ifndef __NVIC_PRIO_BITS
  #define __NVIC_PRIO_BITS          4
#endif

/* SystemCoreClock vem do system_stm32f3xx.c */
extern uint32_t SystemCoreClock;

/*==========================================================
 * Kernel basics
 *==========================================================*/
#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0        /* Se quiser usar vApplicationTickHook, troque para 1 */
#define configCPU_CLOCK_HZ                      ( SystemCoreClock )
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 )   /* 1ms */
#define configMAX_PRIORITIES                    7
#define configMINIMAL_STACK_SIZE                ( ( unsigned short ) 128 ) /* palavras (4B) */
#define configMAX_TASK_NAME_LEN                 16
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_TIME_SLICING                  1
#define configUSE_NEWLIB_REENTRANT              0  /* ligue somente se usar newlib reentrante */

/*==========================================================
 * Memória
 *==========================================================*/
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 8 * 1024 ) ) /* ajuste conforme necessidade */
#define configAPPLICATION_ALLOCATED_HEAP        0

/*==========================================================
 * Recursos (Queues, Semáforos, Mutexes, Timers)
 *==========================================================*/
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               8

/* Timers de software */
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               ( configMAX_PRIORITIES - 1 )
#define configTIMER_QUEUE_LENGTH                8
#define configTIMER_TASK_STACK_DEPTH            ( configMINIMAL_STACK_SIZE * 2 )

/*==========================================================
 * Coleta de runtime stats (opcional)
 * - Deixe 0, ou implemente um timer livre e ligue para medir uso de CPU
 *==========================================================*/
#define configGENERATE_RUN_TIME_STATS           0
#if ( configGENERATE_RUN_TIME_STATS == 1 )
  void vConfigureTimerForRunTimeStats(void);
  uint32_t ulGetRunTimeCounterValue(void);
  #define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS() vConfigureTimerForRunTimeStats()
  #define portGET_RUN_TIME_COUNTER_VALUE()         ulGetRunTimeCounterValue()
#endif

/*==========================================================
 * Hooks e segurança
 *==========================================================*/
#define configCHECK_FOR_STACK_OVERFLOW          2  /* 0/1/2 — recomendo 2 */
#define configUSE_MALLOC_FAILED_HOOK            1
#define configASSERT( x )                       if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/* Se ligar os hooks acima, forneça as funções:
   void vApplicationMallocFailedHook(void);
   void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
   void vApplicationIdleHook(void);  (se configUSE_IDLE_HOOK = 1)
   void vApplicationTickHook(void);  (se configUSE_TICK_HOOK = 1)
*/


/*==========================================================
 * API inclusion
 *==========================================================*/
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTaskGetIdleTaskHandle          0
#define INCLUDE_vTaskCleanUpResources           0
#define INCLUDE_vTaskSuspend                    1

/*==========================================================
 * Mapeamento de handlers (Cortex-M)
 * - Deixe o FreeRTOS assumir as interrupções SVC/PendSV/SysTick
 *==========================================================*/
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

/*==========================================================
 * Tickless idle (opcional)
 *==========================================================*/
#define configUSE_TICKLESS_IDLE                 0

/*==========================================================
 * Configuração de interrupções (prioridades)
 *
 * Em STM32F3, __NVIC_PRIO_BITS = 4 → 16 níveis (0..15, 0 = mais alta)
 * Escolhemos:
 *   - LOWEST_INTERRUPT_PRIORITY        = 15
 *   - MAX_SYSCALL_INTERRUPT_PRIORITY   = 5   (interrupções com prioridade numérica <=4 NÃO devem chamar APIs "FromISR")
 *==========================================================*/
#define configPRIO_BITS                         __NVIC_PRIO_BITS
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY 15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

/* Estes são os valores efetivos gravados no registrador de prioridade (shift alinhado a 8 bits) */
#define configKERNEL_INTERRUPT_PRIORITY         ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/*==========================================================
 * Suporte a FPU/MPU (depende da versão do FreeRTOS)
 * Para Cortex-M4F: habilite FPU no boot (CPACR). Aqui informamos ao kernel:
 *==========================================================*/
#define configENABLE_FPU                        1
#define configENABLE_MPU                        0

/*==========================================================
 * Trace (opcional, ex: SEGGER SystemView)
 *==========================================================*/
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/*==========================================================
 * Coexistência com biblioteca padrão (opcional)
 *==========================================================*/
#define configUSE_APPLICATION_TASK_TAG          0

/*==========================================================
 * SMP / multicore (não aplicável aqui)
 *==========================================================*/
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS 0

#endif /* FREERTOS_CONFIG_H */
