/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    led_hal.h
  * @brief   Hardware Abstraction Layer for LED Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the hardware abstraction interface for LED control.
  * It separates hardware-specific details from application logic.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __LED_HAL_H
#define __LED_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief LED Configuration Structure
 */
typedef struct {
    void *port;                /* GPIO port pointer */
    uint16_t pin;              /* GPIO pin number */
    uint8_t active_level;      /* Active level (0 or 1) */
} LED_Config_t;

/**
 * @brief Error codes for HAL operations
 */
typedef enum {
    LED_HAL_OK = 0,
    LED_HAL_ERR_NULL_PTR = -1,
    LED_HAL_ERR_INVALID_PARAM = -2,
    LED_HAL_ERR_HARDWARE = -3
} LED_HAL_Error_t;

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
 * @brief Initialize LED GPIO
 * @param led_cfg Pointer to LED configuration structure
 * @return LED_HAL_OK on success, error code on failure
 */
int HAL_LED_Init(LED_Config_t *led_cfg);

/**
 * @brief Set LED state
 * @param handle LED handle pointer
 * @param state LED state (0 = off, 1 = on)
 */
void HAL_LED_Set(void *handle, uint8_t state);

/**
 * @brief Toggle LED state
 * @param handle LED handle pointer
 */
void HAL_LED_Toggle(void *handle);

/**
 * @brief Get current LED state
 * @param handle LED handle pointer
 * @return LED state (0 = off, 1 = on)
 */
uint8_t HAL_LED_GetState(void *handle);

/**
 * @brief Turn LED on
 * @param handle LED handle pointer
 */
void HAL_LED_On(void *handle);

/**
 * @brief Turn LED off
 * @param handle LED handle pointer
 */
void HAL_LED_Off(void *handle);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __LED_HAL_H */
