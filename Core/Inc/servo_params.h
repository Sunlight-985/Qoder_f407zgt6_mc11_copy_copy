/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    servo_params.h
  * @brief   Servo Parameters Database
  * @version 1.0
  * @date    2026-03-24
  ******************************************************************************
  * @attention
  *
  * This file provides pre-defined servo parameters for common servo models.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SERVO_PARAMS_H
#define __SERVO_PARAMS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "servo_ddl.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/

/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/

/**
 * @brief ES08A Servo Parameters
 * 180° metal gear servo, 2.0kg/cm torque
 */
extern Servo_Params_t SERVO_ES08A;

/**
 * @brief SG90 Servo Parameters
 * 180° plastic gear servo, 1.8kg/cm torque
 */
extern Servo_Params_t SERVO_SG90;

/**
 * @brief MG996R Servo Parameters
 * 180° metal gear servo, 13kg/cm torque
 */
extern Servo_Params_t SERVO_MG996R;

/**
 * @brief HS-422 Servo Parameters
 * 180° standard servo, 3.3kg/cm torque
 */
extern Servo_Params_t SERVO_HS422;

/**
 * @brief S3003 Servo Parameters
 * 180° standard servo, 3.0kg/cm torque
 */
extern Servo_Params_t SERVO_S3003;

/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/

/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief Find servo parameters by model name
 * @param model_name Model name string
 * @return Pointer to servo parameters, NULL if not found
 */
Servo_Params_t* Servo_FindModel(const char *model_name);

/**
 * @brief Validate servo parameters
 * @param params Pointer to servo parameters
 * @return 1 if valid, 0 if invalid
 */
uint8_t Servo_ValidateParams(Servo_Params_t *params);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_PARAMS_H */
