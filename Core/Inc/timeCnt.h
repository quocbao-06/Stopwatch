/*
 * time.h
 *
 *  Created on: Mar 20, 2026
 *      Author: QUOCBAO
 */

#ifndef INC_TIMECNT_H_
#define INC_TIMECNT_H_

#include <stdint.h>

extern volatile uint16_t currentMs;
extern volatile uint8_t  currentSec;
extern volatile uint8_t  currentMin;

void timeCounter(void);

#endif
