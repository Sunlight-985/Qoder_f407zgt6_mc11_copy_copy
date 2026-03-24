/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    led_hal.c
  * @brief   Hardware Abstraction Layer for LED Control (STM32 Implementation)
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the STM32 implementation of LED control HAL.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "led_hal.h"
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
 * @brief Initialize LED GPIO
 * @param led_cfg Pointer to LED configuration structure
 * @return LED_HAL_OK on success, error code on failure
 */
int HAL_LED_Init(LED_Config_t *led_cfg)
{
    if (!led_cfg || !led_cfg->port) {
        return LED_HAL_ERR_NULL_PTR;
    }

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = led_cfg->pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init((GPIO_TypeDef *)led_cfg->port, &GPIO_InitStruct);

    /* Set initial state to off */
    HAL_GPIO_WritePin((GPIO_TypeDef *)led_cfg->port, led_cfg->pin,
                     led_cfg->active_level ? GPIO_PIN_RESET : GPIO_PIN_SET);

    return LED_HAL_OK;
}

/**
 * @brief Set LED state
 * @param handle LED handle pointer
 * @param state LED state (0 = off, 1 = on)
 */
void HAL_LED_Set(void *handle, uint8_t state)
{
    if (!handle) {
        return;
    }

    LED_Config_t *led_cfg = (LED_Config_t *)handle;
    GPIO_PinState pin_state = (state && led_cfg->active_level) ? GPIO_PIN_SET : GPIO_PIN_RESET;

    HAL_GPIO_WritePin((GPIO_TypeDef *)led_cfg->port, led_cfg->pin, pin_state);
}

/**
 * @brief Toggle LED state
 * @param handle LED handle pointer
 */
void HAL_LED_Toggle(void *handle)
{
    if (!handle) {
        return;
    }

    LED_Config_t *led_cfg = (LED_Config_t *)handle;
    HAL_GPIO_TogglePin((GPIO_TypeDef *)led_cfg->port, led_cfg->pin);
}

/**
 * @brief Get current LED state
 * @param handle LED handle pointer
 * @return LED state (0 = off, 1 = on)
 */
uint8_t HAL_LED_GetState(void *handle)
{
    if (!handle) {
        return 0;
    }

    LED_Config_t *led_cfg = (LED_Config_t *)handle;
    GPIO_PinState pin_state = HAL_GPIO_ReadPin((GPIO_TypeDef *)led_cfg->port, led_cfg->pin);

    return (pin_state == GPIO_PIN_SET) ? 1 : 0;
}

/**
 * @brief Turn LED on
 * @param handle LED handle pointer
 */
void HAL_LED_On(void *handle)
{
    HAL_LED_Set(handle, 1);
}

/**
 * @brief Turn LED off
 * @param handle LED handle pointer
 */
void HAL_LED_Off(void *handle)
{
    HAL_LED_Set(handle, 0);
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
