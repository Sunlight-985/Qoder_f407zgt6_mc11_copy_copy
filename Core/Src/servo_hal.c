/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_hal.c
  * @brief   Hardware Abstraction Layer for PWM Servo Control (STM32 Implementation)
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the STM32 implementation of PWM servo control HAL.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "servo_hal.h"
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
 * @brief Initialize PWM for servo control
 * @param pwm_cfg Pointer to PWM configuration structure
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Init(PWM_Config_t *pwm_cfg)
{
    if (!pwm_cfg || !pwm_cfg->timer_handle) {
        return SERVO_HAL_ERR_NULL_PTR;
    }

    TIM_HandleTypeDef *htim = (TIM_HandleTypeDef *)pwm_cfg->timer_handle;

    /* Configure timer for PWM */
    htim->Init.Prescaler = pwm_cfg->prescaler;
    htim->Init.CounterMode = TIM_COUNTERMODE_UP;
    htim->Init.Period = pwm_cfg->period;
    htim->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_PWM_Init(htim) != HAL_OK) {
        return SERVO_HAL_ERR_HARDWARE;
    }

    /* Configure PWM channel */
    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = pwm_cfg->initial_ccr;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    if (HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, pwm_cfg->channel) != HAL_OK) {
        return SERVO_HAL_ERR_HARDWARE;
    }

    return SERVO_HAL_OK;
}

/**
 * @brief Set PWM Compare/Capture Register value
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @param ccr Compare value to set
 */
void HAL_PWM_SetCCR(void *htim, uint32_t channel, uint16_t ccr)
{
    if (!htim) {
        return;
    }
    __HAL_TIM_SET_COMPARE((TIM_HandleTypeDef *)htim, channel, ccr);
}

/**
 * @brief Start PWM output on specified channel
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Start(void *htim, uint32_t channel)
{
    if (!htim) {
        return SERVO_HAL_ERR_NULL_PTR;
    }

    if (HAL_TIM_PWM_Start((TIM_HandleTypeDef *)htim, channel) != HAL_OK) {
        return SERVO_HAL_ERR_HARDWARE;
    }

    return SERVO_HAL_OK;
}

/**
 * @brief Get current PWM CCR value
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return Current CCR value
 */
uint16_t HAL_PWM_GetCCR(void *htim, uint32_t channel)
{
    if (!htim) {
        return 0;
    }
    return __HAL_TIM_GET_COMPARE((TIM_HandleTypeDef *)htim, channel);
}

/**
 * @brief Stop PWM output on specified channel
 * @param htim Timer handle pointer
 * @param channel PWM channel number
 * @return SERVO_HAL_OK on success, error code on failure
 */
int HAL_PWM_Stop(void *htim, uint32_t channel)
{
    if (!htim) {
        return SERVO_HAL_ERR_NULL_PTR;
    }

    if (HAL_TIM_PWM_Stop((TIM_HandleTypeDef *)htim, channel) != HAL_OK) {
        return SERVO_HAL_ERR_HARDWARE;
    }

    return SERVO_HAL_OK;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
