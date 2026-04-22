/*
 * button.c
 *
 *  Created on: Mar 14, 2026
 *      Author: QUOCBAO
 */


#include "button.h"

// Khởi tạo 3 button
Button_t buttons[NUM_BUTTONS] = {
    {{NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE}, 0, ButtonRed_GPIO_Port, ButtonRed_Pin},
    {{NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE}, 0, ButtonGreen_GPIO_Port, ButtonGreen_Pin},
    {{NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE}, 0, ButtonYellow_GPIO_Port, ButtonYellow_Pin}
};

// Xử lý 1 button
void getKeyInput(Button_t *btn)
{
    btn->KeyReg[0] = btn->KeyReg[1];
    btn->KeyReg[1] = btn->KeyReg[2];
    btn->KeyReg[2] = HAL_GPIO_ReadPin(btn->port, btn->pin);

    if(btn->KeyReg[0] == btn->KeyReg[1] && btn->KeyReg[1] == btn->KeyReg[2]) {
        if(btn->KeyReg[3] != btn->KeyReg[2]) {
            btn->KeyReg[3] = btn->KeyReg[2];

            if(btn->KeyReg[2] == PRESSED_STATE) {
                btn->flag = 1;
            }
        }
    }
}

// Quét tất cả button (gọi trong timer interrupt)
void button_scan_all(void)
{
    for(int i = 0; i < NUM_BUTTONS; i++) {
        getKeyInput(&buttons[i]);
    }
}
