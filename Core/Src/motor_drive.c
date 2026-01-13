/*
 * motor_drive.c
 *
 *  Created on: Dec 29, 2025
 *      Author: ysp87
 */


#include "motor_drive.h"
#include <math.h>

// main.c에서 정의한 전역 모터 4개를 extern으로 받음
extern Motor M1, M2, M3, M4;

static void pwm_set_duty(TIM_HandleTypeDef *htim, uint32_t ch, float duty_percent)
{
    if (duty_percent < 0.0f) duty_percent = 0.0f;
    if (duty_percent > 100.0f) duty_percent = 100.0f;

    uint32_t arr = __HAL_TIM_GET_AUTORELOAD(htim);
    uint32_t ccr = (uint32_t)((duty_percent * (float)(arr + 1U)) / 100.0f);
    __HAL_TIM_SET_COMPARE(htim, ch, ccr);
}

static void dir_set(Motor *m, MotorDir dir)
{
    if (m->invert_dir) {
        if (dir == MOTOR_FWD) dir = MOTOR_REV;
        else if (dir == MOTOR_REV) dir = MOTOR_FWD;
    }

    switch (dir) {
    case MOTOR_FWD:
        HAL_GPIO_WritePin(m->inA_port, m->inA_pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(m->inB_port, m->inB_pin, GPIO_PIN_RESET);
        break;
    case MOTOR_REV:
        HAL_GPIO_WritePin(m->inA_port, m->inA_pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(m->inB_port, m->inB_pin, GPIO_PIN_SET);
        break;
    case MOTOR_BRAKE: // <--- 추가: 둘 다 LOW (C=D 조건)
        HAL_GPIO_WritePin(m->inA_port, m->inA_pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(m->inB_port, m->inB_pin, GPIO_PIN_RESET);
        break;
    default:
        HAL_GPIO_WritePin(m->inA_port, m->inA_pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(m->inB_port, m->inB_pin, GPIO_PIN_RESET);
        break;
    }
}


void Motor_Set(Motor *m, MotorDir dir, float duty_percent)
{
    if (dir == MOTOR_STOP) {
        dir_set(m, MOTOR_STOP);
        pwm_set_duty(m->htim_pwm, m->pwm_ch, 0.0f);
        return;
    }

    if (dir == MOTOR_BRAKE) {
       dir_set(m, MOTOR_BRAKE);
       pwm_set_duty(m->htim_pwm, m->pwm_ch, 100.0f); // Enable High (Fast Stop)
       return;
    }

    dir_set(m, dir);
    pwm_set_duty(m->htim_pwm, m->pwm_ch, duty_percent);
}

void Car_Stop(void)
{
    Motor_Set(&M1, MOTOR_STOP, 0);
    Motor_Set(&M2, MOTOR_STOP, 0);
    Motor_Set(&M3, MOTOR_STOP, 0);
    Motor_Set(&M4, MOTOR_STOP, 0);
}

static float clampf(float x, float lo, float hi){
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

// leftDuty/rightDuty: -100~100 (%)
// +면 전진, -면 후진
void Car_Apply_LeftRightDuty(float leftDuty, float rightDuty)
{
    leftDuty  = clampf(leftDuty,  -100.0f, 100.0f);
    rightDuty = clampf(rightDuty, -100.0f, 100.0f);

    // Left: M1, M3
    if (leftDuty >= 0) {
        Motor_Set(&M1, MOTOR_FWD, leftDuty);
        Motor_Set(&M3, MOTOR_FWD, leftDuty);
    } else {
        Motor_Set(&M1, MOTOR_REV, -leftDuty);
        Motor_Set(&M3, MOTOR_REV, -leftDuty);
    }

    // Right: M2, M4
    if (rightDuty >= 0) {
        Motor_Set(&M2, MOTOR_FWD, rightDuty);
        Motor_Set(&M4, MOTOR_FWD, rightDuty);
    } else {
        Motor_Set(&M2, MOTOR_REV, -rightDuty);
        Motor_Set(&M4, MOTOR_REV, -rightDuty);
    }
}

