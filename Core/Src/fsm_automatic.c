#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "data_bus.h"

#define TIMER_TRAFFIC 2

/* Forward declarations for state transitions */
static void state_auto_red1_green2_enter(void);
static void state_auto_red1_yellow2_enter(void);
static void state_auto_green1_red2_enter(void);
static void state_auto_yellow1_red2_enter(void);

/* AUTO_RED1_GREEN2: T1 Red, T2 Green, 7s */
static void state_auto_red1_green2_enter(void){
    fsm_status = FSM_STATE_AUTO_RED1_GREEN2;
    traffic_set(LANE_1, RED);
    traffic_set(LANE_2, GREEN);
    snprintf(first_row_buffer, sizeof(first_row_buffer), "MODE: AUTO");
    setTimer(TIMER_TRAFFIC, time_green);
}
static void state_auto_red1_green2_run(void){
    if (timer_flag[TIMER_TRAFFIC]) {
        timer_flag[TIMER_TRAFFIC] = 0;
        state_auto_red1_yellow2_enter();
    }
}

/* AUTO_RED1_YELLOW2: T1 Red, T2 Yellow, 3s */
static void state_auto_red1_yellow2_enter(void){
    fsm_status = FSM_STATE_AUTO_RED1_YELLOW2;
    traffic_set(LANE_1, RED);
    traffic_set(LANE_2, YELLOW);
    setTimer(TIMER_TRAFFIC, time_yellow);
}
static void state_auto_red1_yellow2_run(void){
    if (timer_flag[TIMER_TRAFFIC]) {
        timer_flag[TIMER_TRAFFIC] = 0;
        state_auto_green1_red2_enter();
    }
}

/* AUTO_GREEN1_RED2: T1 Green, T2 Red, 7s */
static void state_auto_green1_red2_enter(void){
    fsm_status = FSM_STATE_AUTO_GREEN1_RED2;
    traffic_set(LANE_1, GREEN);
    traffic_set(LANE_2, RED);
    setTimer(TIMER_TRAFFIC, time_green);
}
static void state_auto_green1_red2_run(void){
    if (timer_flag[TIMER_TRAFFIC]) {
        timer_flag[TIMER_TRAFFIC] = 0;
        state_auto_yellow1_red2_enter();
    }
}

/* AUTO_YELLOW1_RED2: T1 Yellow, T2 Red, 3s */
static void state_auto_yellow1_red2_enter(void){
    fsm_status = FSM_STATE_AUTO_YELLOW1_RED2;
    traffic_set(LANE_1, YELLOW);
    traffic_set(LANE_2, RED);
    setTimer(TIMER_TRAFFIC, time_yellow);
}
static void state_auto_yellow1_red2_run(void){
    if (timer_flag[TIMER_TRAFFIC]) {
        timer_flag[TIMER_TRAFFIC] = 0;
        state_auto_red1_green2_enter();
    }
}

void fsm_automatic_run(void)
{
    if (fsm_mode != FSM_MODE_AUTOMATIC) return;

    /* AUTO_INIT: run once on reset or after tuning confirm */
    if (fsm_status == FSM_STATE_INIT) {
        snprintf(first_row_buffer, sizeof(first_row_buffer), "MODE: AUTO");
        state_auto_red1_green2_enter();
        return;
    }

    switch (fsm_status) {
    case FSM_STATE_AUTO_RED1_GREEN2:
        state_auto_red1_green2_run();
        break;
    case FSM_STATE_AUTO_RED1_YELLOW2:
        state_auto_red1_yellow2_run();
        break;
    case FSM_STATE_AUTO_GREEN1_RED2:
        state_auto_green1_red2_run();
        break;
    case FSM_STATE_AUTO_YELLOW1_RED2:
        state_auto_yellow1_red2_run();
        break;
    default:
        fsm_status = FSM_STATE_INIT;
        break;
    }
}
