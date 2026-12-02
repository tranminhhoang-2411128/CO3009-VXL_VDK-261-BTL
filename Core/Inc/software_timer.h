/*
 * software_timer.h
 *
 *  Created on: Oct 26, 2026
 *      Author: Hoang
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define ISR_TICK 10
#define NUMBER_OF_S_TIMERS 6
/*
 * 0: DHT20 (hardware module)
 * 1: LCD   (hardware module)
 * 2: Traffic FSM
 * 3: Tuning invalid display
 * 4: Tuning yellow blink
 * 5: Manual yellow transition
 */
extern volatile int timer_flag[NUMBER_OF_S_TIMERS];
extern volatile int timer_counter[NUMBER_OF_S_TIMERS];

#define TIMER_DHT20 0
#define TIMER_LCD 1
#define TIMER_TRAFFIC 2
#define TIMER_TUNING_ERROR 3
#define TIMER_TUNING_BLINK 4
#define TIMER_MANUAL_TRANSITION 5

void timerInit();
void setTimer(int timer_index, int timer_duration);
/* Returns remaining milliseconds, or 0 when the timer is stopped or invalid. */
int getTimerRemaining(int timer_index);
void timerRun();
void clearTimer(int timer_index);


#endif /* INC_SOFTWARE_TIMER_H_ */
