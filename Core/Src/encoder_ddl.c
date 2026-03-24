/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    encoder_ddl.c
  * @brief   Device Driver Layer for Rotary Encoder
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the device driver layer for rotary encoder.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "encoder_ddl.h"
#include "encoder_hal.h"
#include "system_config.h"
#include <stdio.h>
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
 * @brief Initialize encoder
 */
int Encoder_Init(Encoder_t *encoder)
{
    if (!encoder || !encoder->timer_handle) {
        return ENCODER_DDL_ERR_NULL_PTR;
    }

    /* Initialize encoder hardware */
    Encoder_Config_t enc_cfg = {
        .timer_handle = encoder->timer_handle,
        .button_port = encoder->button_port,
        .button_pin = encoder->button_pin,
        .filter_value = ENCODER_FILTER,
        .period = ENCODER_PERIOD
    };

    if (HAL_Encoder_Init(&enc_cfg) != ENCODER_HAL_OK) {
        return ENCODER_DDL_ERR_HARDWARE;
    }

    /* Start encoder */
    if (HAL_Encoder_Start(encoder->timer_handle, TIM_CHANNEL_ALL) != ENCODER_HAL_OK) {
        return ENCODER_DDL_ERR_HARDWARE;
    }

    /* Reset counter */
    HAL_Encoder_SetCounter(encoder->timer_handle, 0);
    encoder->current_value = 0;
    encoder->last_value = 0;
    encoder->delta = 0;
    encoder->button_state = 1;
    encoder->last_button_state = 1;
    encoder->button_changed = 0;

    return ENCODER_DDL_OK;
}

/**
 * @brief Read encoder value
 */
int16_t Encoder_Read(Encoder_t *encoder)
{
    if (!encoder) {
        return 0;
    }

    encoder->current_value = HAL_Encoder_Read(encoder->timer_handle);
    return encoder->current_value;
}

/**
 * @brief Get encoder delta value
 */
int16_t Encoder_GetDelta(Encoder_t *encoder)
{
    if (!encoder) {
        return 0;
    }

    /* Calculate delta */
    encoder->delta = encoder->current_value - encoder->last_value;
    return encoder->delta;
}

/**
 * @brief Read encoder button state
 */
uint8_t Encoder_ReadButton(Encoder_t *encoder)
{
    if (!encoder) {
        return 1;
    }

    encoder->last_button_state = encoder->button_state;
    encoder->button_state = HAL_Encoder_ReadButton(encoder->button_port, encoder->button_pin);
    encoder->button_changed = (encoder->button_state != encoder->last_button_state) ? 1 : 0;

    return encoder->button_state;
}

/**
 * @brief Check if button state changed
 */
uint8_t Encoder_ButtonChanged(Encoder_t *encoder)
{
    if (!encoder) {
        return 0;
    }
    return encoder->button_changed;
}

/**
 * @brief Check if button is pressed
 */
uint8_t Encoder_IsButtonPressed(Encoder_t *encoder)
{
    if (!encoder) {
        return 0;
    }
    return (encoder->button_state == 0) ? 1 : 0;
}

/**
 * @brief Update encoder (call in main loop)
 */
void Encoder_Update(Encoder_t *encoder)
{
    if (!encoder) {
        return;
    }

    /* Store last value */
    encoder->last_value = encoder->current_value;

    /* Read current value */
    encoder->current_value = HAL_Encoder_Read(encoder->timer_handle);

    /* Calculate delta */
    encoder->delta = encoder->current_value - encoder->last_value;

    /* Read button */
    encoder->last_button_state = encoder->button_state;
    encoder->button_state = HAL_Encoder_ReadButton(encoder->button_port, encoder->button_pin);
    encoder->button_changed = (encoder->button_state != encoder->last_button_state) ? 1 : 0;
}

/**
 * @brief Reset encoder counter
 */
void Encoder_Reset(Encoder_t *encoder)
{
    if (!encoder) {
        return;
    }

    HAL_Encoder_SetCounter(encoder->timer_handle, 0);
    encoder->current_value = 0;
    encoder->last_value = 0;
    encoder->delta = 0;
}

/**
 * @brief Get diagnostics information
 */
void Encoder_GetDiagnostics(Encoder_t *encoder, Encoder_Diagnostics_t *diag)
{
    if (!encoder || !diag) {
        return;
    }

    /* Placeholder for diagnostics */
    diag->total_rotations = 0;
    diag->button_press_count = 0;
    diag->error_count = 0;
}

/**
 * @brief Reset diagnostics counters
 */
void Encoder_ResetDiagnostics(Encoder_t *encoder)
{
    if (!encoder) {
        return;
    }

    /* Reset all diagnostics counters would be stored in encoder structure */
    /* For now, this is a placeholder */
}

/**
 * @brief Debug output encoder status
 */
void Encoder_DebugInfo(Encoder_t *encoder)
{
#if DEBUG_ENABLED && DEBUG_ENCODER
    if (!encoder) {
        printf("Encoder Error: NULL pointer\r\n");
        return;
    }

    printf("=== Encoder Status ===\r\n");
    printf("Current Value: %d\r\n", encoder->current_value);
    printf("Last Value: %d\r\n", encoder->last_value);
    printf("Delta: %d\r\n", encoder->delta);
    printf("Button State: %s\r\n", encoder->button_state ? "Released" : "Pressed");
    printf("Button Changed: %s\r\n", encoder->button_changed ? "Yes" : "No");
    printf("====================\r\n");
#endif
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
