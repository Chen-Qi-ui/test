/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "keyled.h"
#include "lcd.h"
#include <stdint.h>
#include "adc.h"
#include <stdio.h>
volatile uint32_t voltage = 0;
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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for Task_ADC */
osThreadId_t Task_ADCHandle;
const osThreadAttr_t Task_ADC_attributes = {
  .name = "Task_ADC",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_Info */
osThreadId_t Task_InfoHandle;
const osThreadAttr_t Task_Info_attributes = {
  .name = "Task_Info",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void AppTask_ADC(void *argument);
void AppTask_Info(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Task_ADC */
  Task_ADCHandle = osThreadNew(AppTask_ADC, NULL, &Task_ADC_attributes);

  /* creation of Task_Info */
  Task_InfoHandle = osThreadNew(AppTask_Info, NULL, &Task_Info_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_AppTask_ADC */
/**
  * @brief  Function implementing the Task_ADC thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_AppTask_ADC */
void AppTask_ADC(void *argument)
{
  /* USER CODE BEGIN AppTask_ADC */
  /* Infinite loop */
  
  lcd_show_str(0, 15, 16, "Task_ADC:ADC by polling", RED);
  lcd_show_str(0, 30, 16, "ADC Value", RED);
  TickType_t xLastWakeTime = xTaskGetTickCount();
  for(;;)
  {
    HAL_ADC_Start(&hadc1);
    if(HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
    {
      uint32_t adcValue = HAL_ADC_GetValue(&hadc1);
      voltage = adcValue * 3300 / 4095; 
      uint8_t buffer[20];
      sprintf((char *)buffer, "ADC: %4u mV", voltage);
      lcd_show_str(0, 45, 16, buffer, RED);
    }
    vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
  }
  /* USER CODE END AppTask_ADC */
}

/* USER CODE BEGIN Header_AppTask_Info */
/**
* @brief Function implementing the Task_Info thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_AppTask_Info */
void AppTask_Info(void *argument)
{
  /* USER CODE BEGIN AppTask_Info */
  TaskHandle_t taskHandle = Task_ADCHandle;
  TaskStatus_t pxTaskStatus;
  BaseType_t getFreeStackSpace = pdTRUE;
  eTaskState taskState = eInvalid;
  vTaskGetInfo(
      taskHandle,
      &pxTaskStatus,
      getFreeStackSpace,
      taskState
  );
  taskENTER_CRITICAL();
  lcd_show_str(0, 60, 16, "Task Info", RED);
  uint8_t buffer[40];
  sprintf((char *)buffer, "Task Name = %s", pxTaskStatus.pcTaskName);
  lcd_show_str(0, 75, 16, (char *)buffer, RED);

  sprintf((char *)buffer, "Task State = %u", (unsigned int)pxTaskStatus.eCurrentState);
  lcd_show_str(0, 90, 16, (char *)buffer, RED);


  sprintf((char *)buffer, "Task Prio = %u", (unsigned int)pxTaskStatus.uxCurrentPriority);
  lcd_show_str(0, 105, 16, (char *)buffer, RED);

  sprintf((char *)buffer, "Stack High Water Mark = %u", (unsigned int)pxTaskStatus.usStackHighWaterMark);
  lcd_show_str(0, 120, 16, (char *)buffer, RED);





  
  lcd_show_str(0, 135, 16, "High Water Mark of tasks", RED);
  taskHandle = xTaskGetIdleTaskHandle();
  sprintf((char *)buffer, "Idle task = %d", uxTaskGetStackHighWaterMark(taskHandle));
  lcd_show_str(0, 150, 16, (char *)buffer, RED);
  


  sprintf((char *)buffer, "Task_ADC = %d", uxTaskGetStackHighWaterMark(Task_ADCHandle));
  lcd_show_str(0, 165, 16, (char *)buffer, RED);


    sprintf((char *)buffer, "Task_Info = %d", uxTaskGetStackHighWaterMark(Task_InfoHandle));
  lcd_show_str(0, 180, 16, (char *)buffer, RED);
  taskEXIT_CRITICAL(); // Exit critical section
  /* Infinite loop */
  for(;;)
  {
    // osDelay(1);
    for(volatile uint32_t i = 0; i < 100; i++)
    {
      LED1_Toggle();
      vTaskDelay(pdMS_TO_TICKS(300));
    }
    break;
  }
  lcd_show_str(0, 195, 16,"Task_Info Deleted" , RED);
  vTaskDelete(NULL);
  /* USER CODE END AppTask_Info */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

