/*
 * state.h
 *
 *  Created on: Mar 20, 2026
 *      Author: QUOCBAO
 */

#ifndef INC_STATE_H_
#define INC_STATE_H_

#include <stdint.h>

// ---- Định nghĩa enum trạng thái ----
typedef enum {
    RUN_STATE = 1,
    STOP_STATE,
    LAP_STATE
} State_t;

extern State_t state;
extern State_t prevState;
extern State_t returnState;

// ---- Index của phần tử trong mảng LAP ----
extern uint8_t indexLap;
extern uint8_t currentLap;
extern uint8_t lapNeedUpdate;

// ---- Cờ báo chạy time ----
extern uint8_t isRunning;

// ---- Định nghĩa Time ----
typedef struct {
    uint8_t min;
    uint8_t sec;
    uint8_t ms;
} Time_t;

#define MAX_TIME 50
extern Time_t timeLap[MAX_TIME];

// ---- Hàm xử lý trạng thái ----
void handleState();

#endif /* INC_STATE_H_ */
