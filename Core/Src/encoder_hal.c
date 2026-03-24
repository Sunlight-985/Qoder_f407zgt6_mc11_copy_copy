/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    encoder_hal.c
  * @brief   Hardware Abstraction Layer for Rotary Encoder (STM32 Implementation)
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the STM32 implementation of rotary encoder HAL.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "encoder_hal.h"
#include "system_config.h"
#include <string.h>

/* USER CODE BEGIN Includes */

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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* Exported functions --------------------------------------------------------*/

/**
 * @brief Initialize rotary encoder in hardware
 * @param enc_cfg Pointer to encoder configuration structure
 * @return ENCODER_HAL_OK on success, error code on failure
 */
int HAL_Encoder_Init(Encoder_Config_t *enc_cfg)
{
    if (!enc_cfg || !enc_cfg->timer_handle) {
        return ENCODER_HAL_ERR_NULL_PTR;
    }

    TIM_HandleTypeDef *htim = (TIM_HandleTypeDef *)enc_cfg->timer_handle;

    /* Configure timer for encoder mode */
    htim->Init.Prescaler = 0;
    htim->Init.CounterMode = TIM_COUNTERMODE_UP;
    htim->Init.Period = enc_cfg->period;
    htim->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    TIM_Encoder_InitTypeDef sConfig = {0};
    sConfig.EncoderMode = TIM_ENCODERMODE_TI12;
    sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
    sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
    sConfig.IC1Filter = enc_cfg->filter_value;
    sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
    sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
    sConfig.IC2Filter = 0;

    if (HAL_TIM_Encoder_Init(htim, &sConfig) != HAL_OK) {
        return ENCODER_HAL_ERR_HARDWARE;
    }

    return ENCODER_HAL_OK;
}

/**
 * @brief Read encoder counter value
 * @param handle Timer handle pointer
 * @return Current counter value
 */
int16_t HAL_Encoder_Read(void *handle)
{
    if (!handle) {
        return 0;
    }
    return (int16_t)__HAL_TIM_GET_COUNTER((TIM_HandleTypeDef *)handle);
}

/**
 * @brief Set encoder counter value
 * @param handle Timer handle pointer
 * @param value Counter value to set
 */
void HAL_Encoder_SetCounter(void *handle, int16_t value)
{
    if (!handle) {
        return;
    }
    __HAL_TIM_SET_COUNTER((TIM_HandleTypeDef *)handle, value);
}

/**
 * @brief Read encoder button state
 * @param port GPIO port pointer
 * @param pin GPIO pin number
 * @return Button state (0 = pressed, 1 = released)
 */
uint8_t HAL_Encoder_ReadButton(void *port, uint16_t pin)
{
    if (!port) {
        return 1;
    }
    return HAL_GPIO_ReadPin((GPIO_TypeDef *)port, pin);
}

/**
 * @brief Start encoder mode
 * @param handle Timer handle pointer
 * @param channel Timer channels to start
 * @return ENCODER_HAL_OK on success, error code on failure
 */
int HAL_Encoder_Start(void *handle, uint32_t channel)
{
    if (!handle) {
        return ENCODER_HAL_ERR_NULL_PTR;
    }

    if (HAL_TIM_Encoder_Start((TIM_HandleTypeDef *)handle, channel) != HAL_OK) {
        return ENCODER_HAL_ERR_HARDWARE;
    }

    return ENCODER_HAL_OK;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
