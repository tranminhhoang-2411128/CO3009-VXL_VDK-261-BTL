#ifndef FSM_MANUAL_H
#define FSM_MANUAL_H

#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "data_bus.h"

/* BUG-13 FIX: removed corrupted \r\n line that broke every TU including this header */

/* Manual mode FSM — called each iteration of the main while(1) loop */
void fsm_manual_run(void);
/* Safe entry state used by mode manager */
void state_man_all_red_enter(void);


#endif /* FSM_MANUAL_H */
