/*
 * button.h
 *
 *  Created on: Mar 14, 2026
 *      Author: QUOCBAO
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"

#define NORMAL_STATE GPIO_PIN_SET
#define PRESSED_STATE GPIO_PIN_RESET

#define BTN_RED     0
#define BTN_GREEN   1
#define BTN_YELLOW  2

typedef struct {
    int KeyReg[4];
    volatile int flag;

    GPIO_TypeDef* port;
    uint16_t pin;
} Button_t;

// Số lượng button
#define NUM_BUTTONS 3

// Khai báo mảng button
extern Button_t buttons[NUM_BUTTONS];

// Hàm xử lý
void getKeyInput(Button_t *btn);
void button_scan_all(void);

#endif /* INC_BUTTON_H_ */
