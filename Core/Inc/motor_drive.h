/*
 * motor_drive.h
 *
 *  Created on: Dec 29, 2025
 *      Author: ysp87
 */

#ifndef MOTOR_DRIVE_H_
#define MOTOR_DRIVE_H_

#pragma once
#include "stm32f4xx_hal.h"

// 모터 방향
typedef enum {
    MOTOR_STOP = 0,
    MOTOR_FWD,
    MOTOR_REV,
	MOTOR_BRAKE
} MotorDir;

typedef struct {
    TIM_HandleTypeDef *htim_pwm;
    uint32_t pwm_ch;

    GPIO_TypeDef *inA_port; uint16_t inA_pin;
    GPIO_TypeDef *inB_port; uint16_t inB_pin;

    uint8_t invert_dir;   // 0: 정상, 1: FWD/REV 반전
} Motor;

void Motor_Set(Motor *m, MotorDir dir, float duty_percent);
void Car_Stop(void);
//void Car_Forward_70(void);

// (나중에 확장용)
//void Car_TurnRight_Stub(void);
//void Car_TurnLeft_Stub(void);
void Car_Apply_LeftRightDuty(float leftDuty, float rightDuty);


#endif /* MOTOR_DRIVE_H_ */
