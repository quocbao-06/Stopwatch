/*
 * state.c
 *
 *  Created on: Mar 20, 2026
 *      Author: QUOCBAO
 */


#include "state.h"
#include "button.h"
#include <stdint.h>
#include "timeCnt.h"
#include "lcd.h"

// ---- Khởi tạo state ----
State_t state = STOP_STATE;
State_t prevState = STOP_STATE;
State_t returnState = STOP_STATE;

uint8_t isRunning = 0;

Time_t timeLap[MAX_TIME];

uint8_t indexLap = 0;
uint8_t currentLap = 0;
uint8_t lapNeedUpdate = 0;

void resetData() {
    indexLap = 0;

    for(int i = 0; i < MAX_TIME; i++) {
        timeLap[i].min = 0;
        timeLap[i].sec = 0;
        timeLap[i].ms = 0;
    }

    currentMin = 0;
    currentSec = 0;
    currentMs  = 0;

    LCD_Show_RUN(currentMin, currentSec, currentMs);
}

void handleState() {
	switch (state) {

		case RUN_STATE:
			if(buttons[BTN_RED].flag == 1) {
				state = STOP_STATE;
				isRunning = 0;
				buttons[BTN_RED].flag = 0;
				break;
			}

			if(buttons[BTN_GREEN].flag == 1) {
				if (indexLap < MAX_TIME) {
					timeLap[indexLap].min = currentMin;
					timeLap[indexLap].sec = currentSec;
					timeLap[indexLap].ms = currentMs;
					indexLap++;
				}
				buttons[BTN_GREEN].flag = 0;
			}

			if(buttons[BTN_YELLOW].flag == 1) {
				returnState = RUN_STATE;
			    state = LAP_STATE;

			    if(indexLap > 0) {
			        currentLap = indexLap - 1;
			    }

			    buttons[BTN_YELLOW].flag = 0;
			    break;
			}
			break;

		case STOP_STATE:

			if(buttons[BTN_RED].flag == 1) {
				state = RUN_STATE;
				isRunning = 1;
				buttons[BTN_RED].flag = 0;
				break;
			}

			if(buttons[BTN_GREEN].flag == 1) {
				resetData();
				buttons[BTN_GREEN].flag = 0;
			}

			if(buttons[BTN_YELLOW].flag == 1) {
				returnState = STOP_STATE;
			    state = LAP_STATE;

			    if(indexLap > 0) {
			        currentLap = indexLap - 1;
			    }

			    buttons[BTN_YELLOW].flag = 0;
			    break;
			}
			break;

		case LAP_STATE:

			if(buttons[BTN_RED].flag == 1) {
		        if(currentLap > 0) currentLap--;
		        lapNeedUpdate = 1;
		        buttons[BTN_RED].flag = 0;
		    }

		    if(buttons[BTN_GREEN].flag == 1) {
		        if(currentLap < indexLap - 1) currentLap++;
		        lapNeedUpdate = 1;
		        buttons[BTN_GREEN].flag = 0;
		    }

		    if(buttons[BTN_YELLOW].flag == 1) {
		        state = returnState;
		        buttons[BTN_YELLOW].flag = 0;
		        break;
		    }


			if(indexLap == 0) break;
			break;
	}
}
