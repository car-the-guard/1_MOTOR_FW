/*
 * encoder.c
 *
 *  Created on: Jan 2, 2026
 *      Author: ysp87
 */

#include "encoder.h"

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim8;

// 4개 바퀴 엔코더 인스턴스 생성
Encoder Enc1, Enc2, Enc3, Enc4;

// =================================================================
// 초기화 함수
// =================================================================
void Encoder_Init(void)
{
    // [중요] CubeMX에서 설정한 엔코더 모드 타이머와 매핑하세요.
    // 예시: FL=TIM1, FR=TIM2, RL=TIM3, RR=TIM5 (사용자 환경에 맞게 수정 필수!)

    Enc1.htim = &htim1; // 예: 좌전 엔코더 타이머
    Enc2.htim = &htim2; // 예: 우전 엔코더 타이머
    Enc3.htim = &htim3; // 예: 좌후 엔코더 타이머
    Enc4.htim = &htim8; // 예: 우후 엔코더 타이머 (TIM8 가정)

    // [추가] 기본 방향 설정 (나중에 main에서 바꿀 수 있음)
    Enc1.direction = -1;
    Enc2.direction = 1;
    Enc3.direction = -1;
    Enc4.direction = 1;

    // 1. 엔코더 카운팅 시작
    if(Enc1.htim != NULL) HAL_TIM_Encoder_Start(Enc1.htim, TIM_CHANNEL_ALL);
    if(Enc2.htim != NULL) HAL_TIM_Encoder_Start(Enc2.htim, TIM_CHANNEL_ALL);
    if(Enc3.htim != NULL) HAL_TIM_Encoder_Start(Enc3.htim, TIM_CHANNEL_ALL);
    if(Enc4.htim != NULL) HAL_TIM_Encoder_Start(Enc4.htim, TIM_CHANNEL_ALL);

    // 2. 카운터 값 0으로 초기화
    if(Enc1.htim != NULL) __HAL_TIM_SET_COUNTER(Enc1.htim, 0);
    if(Enc2.htim != NULL) __HAL_TIM_SET_COUNTER(Enc2.htim, 0);
    if(Enc3.htim != NULL) __HAL_TIM_SET_COUNTER(Enc3.htim, 0);
    if(Enc4.htim != NULL) __HAL_TIM_SET_COUNTER(Enc4.htim, 0);

    // 3. 변수 초기화
    Enc1.last_counter = 0; Enc1.total_count = 0;
    Enc2.last_counter = 0; Enc2.total_count = 0;
    Enc3.last_counter = 0; Enc3.total_count = 0;
    Enc4.last_counter = 0; Enc4.total_count = 0;
}

// =================================================================
// 속도 계산 함수 (주기적으로 호출 필요)
// dt_ms: 함수가 호출되는 시간 간격 (밀리초 단위, 예: 10ms)
// =================================================================
void Encoder_Update(Encoder *enc, float dt_ms)
{
    if (enc->htim == NULL) return; // 타이머 연결 안 됐으면 패스
    if (dt_ms < 0.1f) return;

    // 1. 현재 카운터 값 읽기
    // (int16_t) 캐스팅을 통해 65535 -> 0 넘어가는 Overflow를 자동 처리함
    int16_t cur_counter = (int16_t)__HAL_TIM_GET_COUNTER(enc->htim);

    // 2. 변화량(Delta) 계산
    int16_t diff = cur_counter - enc->last_counter;

    // ★ [핵심 수정] 하드웨어 방향에 맞춰 부호 보정
    diff = diff * enc->direction;
    // 3. 값 갱신
    enc->last_counter = cur_counter;
    enc->total_count += diff; // 누적 거리 (디버깅용)

    // 4. 속도 계산 (RPM)
    // 공식: (펄스수 / 1회전펄스) * (60초 / dt초)
    // 60000.0f는 1분(60초)을 밀리초로 변환한 값
    float rpm = ((float)diff / COUNTS_PER_REV) * (60000.0f / dt_ms);

    // 5. 속도 계산 (m/s)
    // 공식: RPM * 원주(Pi * D) / 60
    float mps = (rpm * PI * WHEEL_DIA_M) / 60.0f;

    // 6. 결과 저장
    enc->speed_rpm = rpm;
    enc->speed_mps = mps;

    // 방향 판별 (단순 부호 확인)
//    enc->direction = (diff >= 0) ? 1 : -1;
}
