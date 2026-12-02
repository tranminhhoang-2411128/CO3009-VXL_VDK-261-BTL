/*
 * data_bus.c
 *
 *  Created on: Nov 23, 2026
 *      Author: Hoang
 */

#include "data_bus.h"

int data_events = 0;
char first_row_buffer[LCD_COLS + 1] = "row_0_default";
char second_row_buffer[LCD_COLS + 1]  = "row_1_default";

void data_publish(int evt){
	data_events =  data_events | evt;
}

void buffer_update()
{
    int evt = data_events;
    if (evt == 0) return;
    data_events = 0;

    if (evt & EVT_DHT20_NEW) {
		snprintf(second_row_buffer, sizeof(second_row_buffer),
		         "T:%4.1f%cC H:%4.1f%%", temp, 223, humi);
    }
    if (evt & EVT_TRAFFIC_NEW) {
        char lane1_state = ' ';
        char lane2_state = ' ';
        int lane1_extra_ms = 0;
        int lane2_extra_ms = 0;
        int traffic_state_valid = 1;

        uint32_t primask = __get_PRIMASK();
        __disable_irq();
        int stage_remaining_ms = getTimerRemaining(TIMER_TRAFFIC);
        __set_PRIMASK(primask);

        switch (fsm_status) {
        case FSM_STATE_AUTO_RED1_GREEN2:
            lane1_state = 'R';
            lane2_state = 'G';
            lane1_extra_ms = time_yellow;
            break;
        case FSM_STATE_AUTO_RED1_YELLOW2:
            lane1_state = 'R';
            lane2_state = 'Y';
            break;
        case FSM_STATE_AUTO_GREEN1_RED2:
            lane1_state = 'G';
            lane2_state = 'R';
            lane2_extra_ms = time_yellow;
            break;
        case FSM_STATE_AUTO_YELLOW1_RED2:
            lane1_state = 'Y';
            lane2_state = 'R';
            break;
        default:
            traffic_state_valid = 0;
            break;
        }

        if (traffic_state_valid) {
            int lane1_remaining_seconds =
                (stage_remaining_ms + lane1_extra_ms + 999) / 1000;
            int lane2_remaining_seconds =
                (stage_remaining_ms + lane2_extra_ms + 999) / 1000;

            snprintf(first_row_buffer, sizeof(first_row_buffer),
                     "L1:%c%2d  L2:%c%2d",
                     lane1_state,
                     lane1_remaining_seconds,
                     lane2_state,
                     lane2_remaining_seconds);
        }
    }
}
