/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    controller_acl.c
  * @brief   Application Control Layer for System Control
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides the application control layer for the system.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "controller_acl.h"
#include "led_hal.h"
#include "system_config.h"
#include "servo_params.h"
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
 * @brief Initialize controller
 */
int Controller_Init(Controller_t *ctrl)
{
    if (!ctrl) {
        return CONTROLLER_ERR_NULL_PTR;
    }

    /* Initialize servo */
    if (!ctrl->servo) {
        return CONTROLLER_ERR_NULL_PTR;
    }

    /* Set servo parameters to ES08A */
    ctrl->servo->params = &SERVO_ES08A;
    ctrl->servo->step_angle = SERVO_STEP;

    if (Servo_Init(ctrl->servo) != SERVO_DDL_OK) {
        return CONTROLLER_ERR_INVALID_PARAM;
    }

    /* Initialize encoder */
    if (!ctrl->encoder) {
        return CONTROLLER_ERR_NULL_PTR;
    }

    if (Encoder_Init(ctrl->encoder) != ENCODER_DDL_OK) {
        return CONTROLLER_ERR_INVALID_PARAM;
    }

    /* Initialize LED */
    if (!ctrl->led_handle) {
        return CONTROLLER_ERR_NULL_PTR;
    }

    LED_Config_t *led_cfg = (LED_Config_t *)ctrl->led_handle;
    if (HAL_LED_Init(led_cfg) != LED_HAL_OK) {
        return CONTROLLER_ERR_INVALID_PARAM;
    }

    /* Initialize controller state */
    ctrl->current_mode = MODE_MANUAL;
    ctrl->scan_direction = 1;
    ctrl->button_pressed_flag = 0;
    ctrl->button_press_start_time = 0;
    ctrl->last_led_toggle_time = System_GetTick();
    ctrl->last_status_time = System_GetTick();
    ctrl->last_move_time = System_GetTick();

    /* Turn LED off initially */
    HAL_LED_Off(ctrl->led_handle);

    return CONTROLLER_OK;
}

/**
 * @brief Update controller (call in main loop)
 */
void Controller_Update(Controller_t *ctrl)
{
    if (!ctrl) {
        return;
    }

    /* Handle encoder input */
    Controller_HandleEncoder(ctrl);

    /* Handle button input */
    Controller_HandleButton(ctrl);

    /* Update servo control */
    Controller_UpdateServo(ctrl);

    /* Update LED status */
    Controller_UpdateLED(ctrl);

    /* Output system status */
    Controller_OutputStatus(ctrl);
}

/**
 * @brief Handle encoder input
 */
void Controller_HandleEncoder(Controller_t *ctrl)
{
    if (!ctrl || !ctrl->encoder) {
        return;
    }

    /* Update encoder */
    Encoder_Update(ctrl->encoder);

    /* Only process in manual mode and when button not pressed */
    if (ctrl->current_mode == MODE_MANUAL && !Encoder_IsButtonPressed(ctrl->encoder)) {
        int16_t delta = Encoder_GetDelta(ctrl->encoder);

        if (delta != 0) {
            if (delta > 0) {
                /* Clockwise rotation */
                ctrl->servo->target_angle += SERVO_STEP;
                if (ctrl->servo->target_angle > SERVO_MAX_ANGLE) {
                    ctrl->servo->target_angle = SERVO_MAX_ANGLE;
                }
            } else {
                /* Counter-clockwise rotation */
                ctrl->servo->target_angle -= SERVO_STEP;
                if (ctrl->servo->target_angle < SERVO_MIN_ANGLE) {
                    ctrl->servo->target_angle = SERVO_MIN_ANGLE;
                }
            }
        }
    }
}

/**
 * @brief Handle button input
 */
void Controller_HandleButton(Controller_t *ctrl)
{
    if (!ctrl || !ctrl->encoder) {
        return;
    }

    /* Check for button state change */
    if (Encoder_ButtonChanged(ctrl->encoder)) {
        if (Encoder_IsButtonPressed(ctrl->encoder)) {
            /* Button pressed */
            ctrl->button_press_start_time = System_GetTick();
            ctrl->button_pressed_flag = 0;
            ctrl->last_led_toggle_time = System_GetTick();
        } else {
            /* Button released */
            uint32_t press_duration = System_GetTick() - ctrl->button_press_start_time;

            if (press_duration < LONG_PRESS_MS) {
                /* Short press - center servo */
                ctrl->servo->target_angle = SERVO_NEUTRAL_ANGLE;
                ctrl->last_led_toggle_time = System_GetTick();
                printf("Button Short Press - Servo Center\r\n");
            } else {
                /* Long press - toggle mode */
                if (ctrl->current_mode == MODE_MANUAL) {
                    ctrl->current_mode = MODE_AUTO_SCAN;
                    ctrl->servo->current_angle = SERVO_MIN_ANGLE;
                    ctrl->servo->target_angle = SERVO_MIN_ANGLE;
                    ctrl->scan_direction = 1;
                    printf("Button Long Press - Enter AUTO_SCAN Mode\r\n");
                } else {
                    ctrl->current_mode = MODE_MANUAL;
                    ctrl->servo->target_angle = ctrl->servo->current_angle;
                    printf("Button Long Press - Enter MANUAL Mode\r\n");
                }
            }
            ctrl->button_pressed_flag = 0;
        }
    }

    /* Check for long press while holding */
    if (Encoder_IsButtonPressed(ctrl->encoder) && !ctrl->button_pressed_flag) {
        if (System_GetTick() - ctrl->button_press_start_time >= LONG_PRESS_MS) {
            ctrl->button_pressed_flag = 1;
            ctrl->last_led_toggle_time = System_GetTick();
        }
    }
}

/**
 * @brief Update servo control
 */
void Controller_UpdateServo(Controller_t *ctrl)
{
    if (!ctrl || !ctrl->servo) {
        return;
    }

    if (ctrl->current_mode == MODE_AUTO_SCAN) {
        /* Auto scan mode */
        Servo_AutoScan(ctrl->servo, &ctrl->scan_direction);
    } else {
        /* Manual mode - smooth movement */
        Servo_Update(ctrl->servo);
    }
}

/**
 * @brief Update LED status
 */
void Controller_UpdateLED(Controller_t *ctrl)
{
    if (!ctrl || !ctrl->servo || !ctrl->led_handle) {
        return;
    }

    uint32_t current_time = System_GetTick();

    if (ctrl->button_pressed_flag) {
        /* Fast blink during long press */
        if (current_time - ctrl->last_led_toggle_time >= FAST_BLINK_MS) {
            HAL_LED_Toggle(ctrl->led_handle);
            ctrl->last_led_toggle_time = current_time;
        }
    } else if (Servo_IsMoving(ctrl->servo) || ctrl->current_mode == MODE_AUTO_SCAN) {
        /* Normal blink during movement or auto scan */
        uint32_t period = BLINK_ON_MS + BLINK_OFF_MS;
        uint32_t elapsed = current_time - ctrl->last_led_toggle_time;

        if (elapsed >= BLINK_ON_MS) {
            HAL_LED_Off(ctrl->led_handle);
        } else {
            HAL_LED_On(ctrl->led_handle);
        }

        if (elapsed >= period) {
            ctrl->last_led_toggle_time = current_time;
        }

        if (Servo_IsMoving(ctrl->servo)) {
            ctrl->last_move_time = current_time;
        }
    } else {
        /* Turn off LED after move completion */
        uint32_t time_since_last_move = current_time - ctrl->last_move_time;
        if (time_since_last_move > LED_TIMEOUT_MS) {
            HAL_LED_Off(ctrl->led_handle);
        }
    }
}

/**
 * @brief Output system status via UART
 */
void Controller_OutputStatus(Controller_t *ctrl)
{
    if (!ctrl) {
        return;
    }

    uint32_t current_time = System_GetTick();

    if (current_time - ctrl->last_status_time >= STATUS_OUTPUT_MS) {
        printf("Mode: %s\r\n", ctrl->current_mode == MODE_MANUAL ? "MANUAL" : "AUTO_SCAN");
        printf("Servo Angle: %d degrees\r\n", Servo_GetAngle(ctrl->servo));
        printf("Servo Target: %d degrees\r\n", Servo_GetTargetAngle(ctrl->servo));
        printf("Encoder: %d\r\n", Encoder_Read(ctrl->encoder));
        printf("Time: %lu ms\r\n", current_time);
        printf("----------------------------------------\r\n");
        ctrl->last_status_time = current_time;
    }
}

/**
 * @brief Switch system mode
 */
int Controller_SwitchMode(Controller_t *ctrl, SystemMode_t new_mode)
{
    if (!ctrl) {
        return CONTROLLER_ERR_NULL_PTR;
    }

    if (new_mode >= MODE_CUSTOM) {
        return CONTROLLER_ERR_INVALID_PARAM;
    }

    ctrl->current_mode = new_mode;

    if (new_mode == MODE_AUTO_SCAN) {
        ctrl->servo->current_angle = SERVO_MIN_ANGLE;
        ctrl->servo->target_angle = SERVO_MIN_ANGLE;
        ctrl->scan_direction = 1;
    } else {
        ctrl->servo->target_angle = ctrl->servo->current_angle;
    }

    return CONTROLLER_OK;
}

/**
 * @brief Get current system mode
 */
SystemMode_t Controller_GetMode(Controller_t *ctrl)
{
    if (!ctrl) {
        return MODE_MANUAL;
    }
    return ctrl->current_mode;
}

/**
 * @brief Get diagnostics information
 */
void Controller_GetDiagnostics(Controller_t *ctrl, Controller_Diagnostics_t *diag)
{
    if (!ctrl || !diag) {
        return;
    }

    /* Placeholder for diagnostics */
    diag->total_loop_count = 0;
    diag->mode_switch_count = 0;
    diag->button_press_count = 0;
    diag->servo_move_count = 0;
}

/**
 * @brief Reset diagnostics counters
 */
void Controller_ResetDiagnostics(Controller_t *ctrl)
{
    if (!ctrl) {
        return;
    }

    /* Reset all diagnostics counters would be stored in controller structure */
    /* For now, this is a placeholder */
}

/**
 * @brief Debug output controller status
 */
void Controller_DebugInfo(Controller_t *ctrl)
{
#if DEBUG_ENABLED && DEBUG_CONTROLLER
    if (!ctrl) {
        printf("Controller Error: NULL pointer\r\n");
        return;
    }

    printf("=== Controller Status ===\r\n");
    printf("Mode: %s\r\n", ctrl->current_mode == MODE_MANUAL ? "MANUAL" : "AUTO_SCAN");
    printf("Scan Direction: %d\r\n", ctrl->scan_direction);
    printf("Button Pressed Flag: %d\r\n", ctrl->button_pressed_flag);
    printf("Button Press Duration: %lu ms\r\n",
           Encoder_IsButtonPressed(ctrl->encoder) ?
           (System_GetTick() - ctrl->button_press_start_time) : 0);
    printf("========================\r\n");

    Servo_DebugInfo(ctrl->servo);
    Encoder_DebugInfo(ctrl->encoder);
#endif
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
