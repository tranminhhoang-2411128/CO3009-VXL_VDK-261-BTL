/*
 * software_timer.c
 *
 *  Created on: Oct 27, 2026
 *      Author: Hoang
 */
#include "software_timer.h"

volatile int timer_flag[NUMBER_OF_S_TIMERS];
volatile int timer_counter[NUMBER_OF_S_TIMERS];

void timerInit(){
	for (int i = 0; i < NUMBER_OF_S_TIMERS; i++){
		timer_flag[i] = 0;
		timer_counter[i] = -1;
	}
}

void setTimer(int timer_index, int timer_duration){
	if (timer_index < 0 || timer_index >= NUMBER_OF_S_TIMERS) return;
	timer_flag[timer_index] = 0;
	timer_counter[timer_index] = timer_duration / ISR_TICK;
}

int getTimerRemaining(int timer_index){
	if (timer_index < 0 || timer_index >= NUMBER_OF_S_TIMERS) return 0;
	if (timer_counter[timer_index] <= 0) return 0;
	return timer_counter[timer_index] * ISR_TICK;
}

void timerRun(){
	for (int i = 0; i < NUMBER_OF_S_TIMERS; i++){
		if (timer_counter[i] > 0){
			timer_counter[i]--;
			if (timer_counter[i] == 0){
				timer_flag[i] = 1;
			}
		}
	}
}

void clearTimer(int timer_index)
{
    if (timer_index >= 0 && timer_index < NUMBER_OF_S_TIMERS) {
        timer_flag[timer_index] = 0;
        timer_counter[timer_index] = -1;
    }
}

