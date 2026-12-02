#include "global.h"

fsm_state_t fsm_status = FSM_STATE_INIT;
fsm_mode_t  fsm_mode   = FSM_MODE_AUTOMATIC;

/* Default durations in ms: Red 10s, Green 7s, Yellow 3s */
int time_red    = 10000;
int time_green  =  7000;
int time_yellow =  3000;


