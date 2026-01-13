/*
 * encoder.h
 *
 *  Created on: Jan 2, 2026
 *      Author: ysp87
 */

#ifndef ENCODER_H_
#define ENCODER_H_

#include "main.h" // HAL 라이브러리 및 main 설정 포함
#include <math.h>

// =================================================================
// [사용자 설정] 하드웨어 물리 제원
// =================================================================
// 1. 모터 스펙 (CHR GM25-370 350RPM 모델)
#define ENCODER_PPR      11      // 모터 축 1회전당 펄스 수
#define GEAR_RATIO       34.0f   // 350RPM 모델 감속비 (약 34:1)

// 2. 바퀴 및 계산 상수
#define WHEEL_DIA_M      0.13f   // 바퀴 지름 13cm = 0.13m
#define PI               3.141592f

// 3. 최종 계산 상수 (STM32 4체배 모드 기준)
// 11(PPR) * 34(기어비) * 4(체배) = 바퀴 1회전당 약 1496 카운트
#define COUNTS_PER_REV   (ENCODER_PPR * GEAR_RATIO * 4.0f)
//#define COUNTS_PER_REV   374.0f

// =================================================================
// 엔코더 구조체 정의
// =================================================================
typedef struct {
    TIM_HandleTypeDef *htim;    // 엔코더용 타이머 핸들 (예: &htim1)
    int16_t  last_counter;      // 이전 카운트 값 (Overflow 감지용)
    int32_t  total_count;       // 누적 이동 거리 (디버깅/위치제어용)

    float    speed_rpm;         // 현재 속도 (RPM)
    float    speed_mps;         // 현재 속도 (m/s)

    int      direction;         // 1:전진, -1:후진 (필요시 사용)
} Encoder;

// 전역 변수 선언 (main.c에서 접근 가능하도록)
extern Encoder Enc1; // FL (좌전)
extern Encoder Enc2; // FR (우전)
extern Encoder Enc3; // RL (좌후)
extern Encoder Enc4; // RR (우후)

// 함수 프로토타입
void Encoder_Init(void);
void Encoder_Update(Encoder *enc, float dt_ms);

#endif /* ENCODER_H_ */
