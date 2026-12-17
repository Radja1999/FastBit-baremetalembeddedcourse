/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "led.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t  current_task = 1; //task1 is running
uint32_t g_tick_count = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
__attribute__((naked)) void init_scheduler_stack(uint32_t sched_top_of_stack);
void init_tasks_stack(void);
void enable_processor_faults(void);
__attribute__((naked)) void switch_sp_to_psp(void);
void save_psp_value (uint32_t current_psp_value);
void update_next_task(void);
void init_systick_timer(uint32_t tick_hz);
void SysTick_Handler(void);
void idle_handler(void);
void task1_handler(void);   //This is task 1
void task2_handler(void);   //This is task 2
void task3_handler(void);   //This is task 3
void task4_handler(void);   //This is task 4
void task_delay(uint32_t tick_count);

typedef struct
{
        uint32_t psp_value;
        uint32_t block_count;
        uint8_t current_state;
        void (*task_handler)(void);
}TCB_t;

TCB_t user_tasks[MAX_TASKS];

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
  SysTick->CTRL = 0U;
  SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;

  /* USER CODE BEGIN SysInit */
  enable_processor_faults();
  init_scheduler_stack(SCHED_STACK_START);
  init_tasks_stack();
  init_systick_timer(TICK_HZ);
  switch_sp_to_psp();
  task1_handler();
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  printf("Hello World!\n");
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void idle_handler(void)
{
    while(1);
}

void task1_handler(void)
{
    led_init();

    while(1)
    {
        printf("This is task 1\n");
        led_on();
        task_delay(DELAY_COUNT_1S);
        led_off();
        task_delay(DELAY_COUNT_1S);
    }
}

void task2_handler(void)
{
    while(1)
    {
        printf("This is task 2\n");
    }
}

void task3_handler(void)
{
    while(1)
    {
        printf("This is task 3\n");
    }
}

void task4_handler(void)
{
    while(1)
    {
        printf("This is task 4\n");
    }
}

void init_systick_timer(uint32_t tick_hz)
{
    uint32_t *pSRVR = (uint32_t*)0xE000E014;
    uint32_t *pSCSR = (uint32_t*)0xE000E010;
    uint32_t count_value = SYSTICK_TIM_CLK/tick_hz -1;

    // clear the value in SVR
    *pSRVR &= ~(0x00FFFFFFFF);

    // load value into SVR
    *pSRVR |= count_value;

    //do some settings
    *pSCSR |= (1<<1);   //enable systick exception request
    *pSCSR |= (1<<2);   //Indicates the clock source, processor clock source
    //enable the systick
    *pSCSR |= (1<<0);   //enable the counter
}

__attribute__((naked)) void init_scheduler_stack(uint32_t sched_top_of_stack)
{
    __asm volatile("MSR MSP,%0": : "r" (sched_top_of_stack) : );
    __asm volatile("BX LR");
}

void init_tasks_stack(void)
{
    uint32_t *pPSP;
    user_tasks[0].current_state= TASK_READY_STATE;
    user_tasks[1].current_state= TASK_READY_STATE;
    user_tasks[2].current_state= TASK_READY_STATE;
    user_tasks[3].current_state= TASK_READY_STATE;
    user_tasks[4].current_state= TASK_READY_STATE;

    user_tasks[0].psp_value = IDLE_STACK_START;
    user_tasks[1].psp_value = T1_STACK_START;
    user_tasks[2].psp_value = T2_STACK_START;
    user_tasks[3].psp_value = T3_STACK_START;
    user_tasks[4].psp_value = T4_STACK_START;

    user_tasks[0].task_handler = idle_handler;
    user_tasks[1].task_handler = task1_handler;
    user_tasks[2].task_handler = task2_handler;
    user_tasks[3].task_handler = task3_handler;
    user_tasks[4].task_handler = task4_handler;

    for (int i = 0; i< MAX_TASKS; i++)
    {
        pPSP = (uint32_t*)user_tasks[i].psp_value;
        pPSP--;
        *pPSP = DUMMY_XPSR; //0x0010000
        pPSP--; //PC
        *pPSP = (uint32_t)(user_tasks[i].task_handler);
        pPSP--; //LR
        *pPSP = 0xFFFFFFFD;
        for (int j = 0; j < 13; j++)
        {
            pPSP--; //PC
            *pPSP = 0x00000000;
        }

        user_tasks[i].psp_value = (uint32_t)pPSP;
    }
}

void enable_processor_faults(void)
{
    uint32_t *pSHCSR = (uint32_t*)0xE000ED24;
    *pSHCSR |= ( 1 << 16);   //mem managee
    *pSHCSR |= ( 1 << 17);   //bus fault
    *pSHCSR |= ( 1 << 18);   //usage fault
}

uint32_t get_psp_value(void)
{
    return (user_tasks[current_task].psp_value);
}

__attribute__((naked)) void switch_sp_to_psp(void)
{
    //1. initialize the PSP with TASK1 stack start
    __asm volatile ("PUSH {LR}"); //preserve LR which connects back to main()
    __asm volatile ("BL get_psp_value");
    __asm volatile ("MSR PSP,R0");  //initialize PSP
    __asm volatile ("POP {LR}");    //pops back LR

    //2. change SP to PSP using CONTROL register
    __asm volatile ("MOV R0,#0x02");
    __asm volatile ("MSR CONTROL,R0");
    __asm volatile ("BX LR"); //return to main function

}


__attribute__((naked)) void PendSV_Handler(void)
{
    /* verify SysTick actives after scheduler start */
    __asm volatile ("TST LR, #4");
    __asm volatile ("BNE 1f");
    __asm volatile ("B HAL_IncTick");
    __asm volatile ("1:");
    /*save the context of the current task*/
    //1. Get current running task's PSP value
    __asm volatile ("MRS R0,PSP");
    //2. Using that PSP value store SF2 (R4 to R11)
    __asm volatile ("STMDB R0!,{R4-R11}");
    __asm volatile ("PUSH {LR}");
    //3. Save the current vvalue of PSP
    __asm volatile ("BL save_psp_value");

    /*Retrieve the context of the next task*/
    //1. Decide nect task to run
    __asm volatile ("BL update_next_task");
    //2. get its past psp value
    __asm volatile ("BL get_psp_value");
    //3. Using thast PSP value retrieve SF2 (R4 to R11)
    __asm volatile ("LDMIA R0!,{R4-R11}");
    //4. Update PSP and exit
    __asm volatile ("MSR PSP,R0");
    __asm volatile ("POP {LR}");
    __asm volatile ("BX LR");
}

void update_global_tick_count(void)
{
    g_tick_count++;
}

void unblock_task(void)
{
    for (int i = 1; i< MAX_TASKS; i++)
    {
        if (user_tasks[i].current_state != TASK_READY_STATE)
        {
            if (user_tasks[i].block_count == g_tick_count)  //time expired --> unlock task
            {
                user_tasks[i].current_state = TASK_READY_STATE;
            }
        }
    }
}

void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
    uint32_t *pICSR = (uint32_t*)0xE000ED04;

    update_global_tick_count();
    unblock_task();
    //pend the pendsv exceoption
    *pICSR |= 1<<28;    //pendSV exception

  /* USER CODE END SysTick_IRQn 0 */
  //HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/* USER CODE BEGIN 1 */

void schedule(void)
{
    uint32_t *pICSR = (uint32_t*)0xE000ED04;
    *pICSR |= 1<<28;    //pendSV exception
}

void task_delay(uint32_t tick_count)
{
    //disable interrupt to avoid race condition on "g_tick_count"
    INTERRUPT_DISABLE();

    if (current_task)   //not block task idle (0)
    {
        user_tasks[current_task].block_count = g_tick_count + tick_count;
        user_tasks[current_task].current_state = TASK_BLOCKED_STATE;
        schedule();
    }

    //ENable interrupt
    INTERRUPT_ENABLE();
}

void save_psp_value (uint32_t current_psp_value)
{
    user_tasks[current_task].psp_value = current_psp_value;
}

void update_next_task(void)
{
    int state = TASK_BLOCKED_STATE;

    for (int i = 0; i < (MAX_TASKS); i++)
    {
        current_task++;
        current_task %= MAX_TASKS;
        state = user_tasks[current_task].current_state;
        if ((state == TASK_READY_STATE) && (current_task != 0))
        {
            break; //found first task in ready state
        }
    }

    if (state != TASK_READY_STATE)
    {
        current_task = 0;   //it's the idle task, all other task are not ready
    }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
