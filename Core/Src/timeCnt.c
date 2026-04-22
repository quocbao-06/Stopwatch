/*
 * time.c
 *
 *  Created on: Mar 20, 2026
 *      Author: QUOCBAO
 */


#include "timeCnt.h"
#include "state.h"

/* ==== TIME ==== */
volatile uint16_t currentMs = 0;
volatile uint8_t  currentSec = 0;
volatile uint8_t  currentMin = 0;

void timeCounter(void)
{
	if(isRunning)
	{
	    currentMs++;

	    if(currentMs >= 100)
	    {
	        currentMs = 0;
	        currentSec++;

	        if(currentSec >= 60)
	        {
	            currentSec = 0;
	            currentMin++;
	        }
	    }
	}
}
