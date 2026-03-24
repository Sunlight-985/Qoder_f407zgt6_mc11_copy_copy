/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    system_config.h
  * @brief   System Configuration Parameters
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides system-wide configuration parameters.
  * All timing, angle, and operational parameters are defined here.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SYSTEM_CONFIG_H
#define __SYSTEM_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/

/* Servo Configuration */
#define SERVO_MIN_ANGLE          0       /* Minimum servo angle (degrees) */
#define SERVO_MAX_ANGLE          180     /* Maximum servo angle (degrees) */
#define SERVO_NEUTRAL_ANGLE      90      /* Neutral servo angle (degrees) */
#define SERVO_MIN_CCR            500     /* Minimum CCR value (0.5ms) */
#define SERVO_MAX_CCR            2500    /* Maximum CCR value (2.5ms) */
#define SERVO_NEUTRAL_CCR        1500    /* Neutral CCR value (1.5ms) */
#define SERVO_STEP               5       /* Servo step angle (degrees) */

/* Timing Configuration */
#define LOOP_DELAY_MS            50      /* Main loop delay (ms) */
#define SERVO_MOVE_DELAY_MS      20      /* Servo move delay (ms) */
#define STATUS_OUTPUT_MS         2000    /* Status output interval (ms) */
#define LONG_PRESS_MS            2000    /* Long press threshold (ms) */

/* LED Configuration */
#define BLINK_ON_MS              200     /* LED blink on time (ms) */
#define BLINK_OFF_MS             800     /* LED blink off time (ms) */
#define FAST_BLINK_MS            100     /* LED fast blink period (ms) */
#define LED_TIMEOUT_MS           1000    /* LED timeout after move (ms) */

/* Encoder Configuration */
#define ENCODER_FILTER           15      /* Encoder filter value */
#define ENCODER_PERIOD           65535   /* Encoder counter period */

/* PWM Configuration */
#define PWM_FREQUENCY            50      /* PWM frequency (Hz) */
#define PWM_RESOLUTION           16      /* PWM resolution (bits) */

/* UART Configuration */
#define UART_BAUDRATE            115200  /* UART baudrate */

/* Debug Configuration */
#define DEBUG_ENABLED            1       /* Enable debug output */
#define DEBUG_SERVO              1       /* Enable servo debug */
#define DEBUG_ENCODER            1       /* Enable encoder debug */
#define DEBUG_CONTROLLER         1       /* Enable controller debug */

/* Error Handling */
#define ERROR_HANDLER_ENABLED    1       /* Enable error handler */

/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/

#define IS_ANGLE_VALID(angle)    ((angle) >= SERVO_MIN_ANGLE && (angle) <= SERVO_MAX_ANGLE)
#define IS_CCR_VALID(ccr)        ((ccr) >= SERVO_MIN_CCR && (ccr) <= SERVO_MAX_CCR)

/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief Get system tick count
 * @return System tick count in milliseconds
 */
uint32_t System_GetTick(void);

/**
 * @brief System delay
 * @param ms Delay time in milliseconds
 */
void System_Delay(uint32_t ms);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEM_CONFIG_H */
