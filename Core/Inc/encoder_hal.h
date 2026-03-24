/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    encoder_hal.h
  * @brief   Hardware Abstraction Layer for Rotary Encoder
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the hardware abstraction interface for rotary encoder.
  * It separates hardware-specific details from application logic.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __ENCODER_HAL_H
#define __ENCODER_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/**
 * @brief Encoder Configuration Structure
 */
typedef struct {
    void *timer_handle;        /* Timer handle for encoder mode */
    void *button_port;         /* GPIO port for button */
    uint16_t button_pin;       /* GPIO pin for button */
    uint32_t filter_value;     /* Input filter value */
    uint32_t period;           /* Counter period */
} Encoder_Config_t;

/**
 * @brief Error codes for HAL operations
 */
typedef enum {
    ENCODER_HAL_OK = 0,
    ENCODER_HAL_ERR_NULL_PTR = -1,
    ENCODER_HAL_ERR_INVALID_PARAM = -2,
    ENCODER_HAL_ERR_HARDWARE = -3,
    ENCODER_HAL_ERR_TIMEOUT = -4
} Encoder_HAL_Error_t;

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
 * @brief Initialize rotary encoder in hardware
 * @param enc_cfg Pointer to encoder configuration structure
 * @return ENCODER_HAL_OK on success, error code on failure
 */
int HAL_Encoder_Init(Encoder_Config_t *enc_cfg);

/**
 * @brief Read encoder counter value
 * @param handle Timer handle pointer
 * @return Current counter value
 */
int16_t HAL_Encoder_Read(void *handle);

/**
 * @brief Set encoder counter value
 * @param handle Timer handle pointer
 * @param value Counter value to set
 */
void HAL_Encoder_SetCounter(void *handle, int16_t value);

/**
 * @brief Read encoder button state
 * @param port GPIO port pointer
 * @param pin GPIO pin number
 * @return Button state (0 = pressed, 1 = released)
 */
uint8_t HAL_Encoder_ReadButton(void *port, uint16_t pin);

/**
 * @brief Start encoder mode
 * @param handle Timer handle pointer
 * @param channel Timer channels to start
 * @return ENCODER_HAL_OK on success, error code on failure
 */
int HAL_Encoder_Start(void *handle, uint32_t channel);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __ENCODER_HAL_H */
