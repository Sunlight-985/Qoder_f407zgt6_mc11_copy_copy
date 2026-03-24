/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_hal.h
  * @brief   Hardware Abstraction Layer for PWM Servo Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the hardware abstraction interface for PWM servo control.
  * It separates hardware-specific details from application logic.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SERVO_HAL_H
#define __SERVO_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief PWM Configuration Structure
 */
typedef struct {
    void *timer_handle;        /* Timer handle (TIM_HandleTypeDef *) */
    uint32_t channel;          /* PWM channel */
    uint8_t pin;               /* GPIO pin number (for Arduino/ESP32) */
    uint32_t frequency;        /* PWM frequency in Hz */
    uint32_t resolution;       /* PWM resolution bits */
    uint16_t initial_ccr;      /* Initial CCR value */
    uint32_t prescaler;        /* Timer prescaler */
    uint32_t period;           /* Timer period (ARR) */
} PWM_Config_t;

/**
 * @brief Error codes for HAL operations
 */
typedef enum {
    SERVO_HAL_OK = 0,
    SERVO_HAL_ERR_NULL_PTR = -1,
    SERVO_HAL_ERR_INVALID_PARAM = -2,
    SERVO_HAL_ERR_HARDWARE = -3,
    SERVO_HAL_ERR_TIMEOUT = -4
} Servo_HAL_Error_t;

/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/

/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/

/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief Initialize PWM for servo control
 * @param pwm_cfg Pointer to PWM configuration structure
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg);

/**
 * @brief Set PWM Compare/Capture Register value
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @param ccr Compare value to set
 */
void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr);

/**
 * @brief Start PWM output on specified channel
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Start(void *htim, uint32_t channel);

/**
 * @brief Get current PWM CCR value
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return Current CCR value
 */
uint16_t HAL_PWM_GetCCR(void *htim, uint32_t channel);

/**
 * @brief Stop PWM output on specified channel
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Stop(void *htim, uint32_t channel);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_HAL_H */
