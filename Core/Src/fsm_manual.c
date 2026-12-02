#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "button.h"
#include "data_bus.h"

/* Forward declarations */
static void state_man_red1_green2_enter(void);
static void state_man_red1_yellow2_enter(void);
static void state_man_green1_red2_enter(void);
static void state_man_yellow1_red2_enter(void);

/* MAN_ALL_RED: safe entry state */
void state_man_all_red_enter(void){
    fsm_status = FSM_STATE_MAN_ALL_RED;
    traffic_set(LANE_1, RED);
    traffic_set(LANE_2, RED);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MODE: MANUAL");
}
static void state_man_all_red_run(void){
    if (button_flag[1]) {
        button_flag[1] = 0;
        state_man_red1_green2_enter();
    }
}

/* MAN_RED1_GREEN2 */
static void state_man_red1_green2_enter(void){
    fsm_status = FSM_STATE_MAN_RED1_GREEN2;
    traffic_set(LANE_1, RED);
    traffic_set(LANE_2, GREEN);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: R1-G2");
}
static void state_man_red1_green2_run(void){
    if (button_flag[1]) {
        button_flag[1] = 0;
        state_man_red1_yellow2_enter();
    }
}

/* MAN_RED1_YELLOW2 */
static void state_man_red1_yellow2_enter(void){
    fsm_status = FSM_STATE_MAN_RED1_YELLOW2;
    traffic_set(LANE_1, RED);
    traffic_set(LANE_2, YELLOW);
    setTimer(TIMER_MANUAL_TRANSITION, time_yellow);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: R1-Y2");
}
static void state_man_red1_yellow2_run(void){
    if (timer_flag[TIMER_MANUAL_TRANSITION]) {
        clearTimer(TIMER_MANUAL_TRANSITION);
        state_man_green1_red2_enter();
        return;
    }
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: R1-Y2 : %2d"
    		, (getTimerRemaining(TIMER_MANUAL_TRANSITION) + 999) / 1000);
}

/* MAN_GREEN1_RED2 */
static void state_man_green1_red2_enter(void){
    fsm_status = FSM_STATE_MAN_GREEN1_RED2;
    traffic_set(LANE_1, GREEN);
    traffic_set(LANE_2, RED);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: G1-R2");
}
static void state_man_green1_red2_run(void){
    if (button_flag[1]) {
        button_flag[1] = 0;
        state_man_yellow1_red2_enter();
    }
}

/* MAN_YELLOW1_RED2 */
static void state_man_yellow1_red2_enter(void){
    fsm_status = FSM_STATE_MAN_YELLOW1_RED2;
    traffic_set(LANE_1, YELLOW);
    traffic_set(LANE_2, RED);
    setTimer(TIMER_MANUAL_TRANSITION, time_yellow);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: Y1-R2");
}
static void state_man_yellow1_red2_run(void){
    if (timer_flag[TIMER_MANUAL_TRANSITION]) {
        clearTimer(TIMER_MANUAL_TRANSITION);
        state_man_red1_green2_enter();
        return;
    }
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MAN: Y1-R2 : %2d"
    		, (getTimerRemaining(TIMER_MANUAL_TRANSITION) + 999) / 1000);
}

void fsm_manual_run(void)
{
    if (fsm_mode != FSM_MODE_MANUAL) return;

    switch (fsm_status) {
    case FSM_STATE_MAN_ALL_RED:
        state_man_all_red_run();
        break;
    case FSM_STATE_MAN_RED1_GREEN2:
        state_man_red1_green2_run();
        break;
    case FSM_STATE_MAN_RED1_YELLOW2:
        state_man_red1_yellow2_run();
        break;
    case FSM_STATE_MAN_GREEN1_RED2:
        state_man_green1_red2_run();
        break;
    case FSM_STATE_MAN_YELLOW1_RED2:
        state_man_yellow1_red2_run();
        break;
    default:
        state_man_all_red_enter();
        break;
    }
}
