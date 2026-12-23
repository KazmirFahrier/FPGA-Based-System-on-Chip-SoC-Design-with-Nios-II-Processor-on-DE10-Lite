#include "sys/alt_stdio.h"
#include "alt_types.h"

#include "../inc/main_includes.h"

// declare some global variables for the delay state machine
volatile alt_u32 LAST_DELAY = 0;
volatile alt_u8  DELAY_MODE = DELAY_MODE_100MS;

// return the count of the alarm that the current delay mode uses
static alt_u32 current_alarm_count(void)
{
    switch(DELAY_MODE)
    {
        case(DELAY_MODE_250MS):
            return ALARM_250MS_CONTEXT.alarm_count;
        case(DELAY_MODE_100MS):
            return ALARM_100MS_CONTEXT.alarm_count;
        case(DELAY_MODE_10MS):
            return ALARM_10MS_CONTEXT.alarm_count;
        case(DELAY_MODE_1MS):
            return ALARM_1MS_CONTEXT.alarm_count;
        default:
            alt_printf("Error: invalid delay mode detected...\n");
            error_loop();
    }

    return 0;   // not reached, error_loop() never returns
}

// the main() loop can call this routine to delay based on the current delay mode
// it waits for the next alarm period to begin
void delay_wait(void)
{
    alt_u32 this_delay;

    if(DELAY_MODE != DELAY_MODE_NONE)
    {
        do      // wait until we see the proper delay count increment
        {
            this_delay = current_alarm_count();
        } while(LAST_DELAY == this_delay);

        LAST_DELAY = this_delay;
    }

}

// the alarms keep counting while main() waits for a key, so LAST_DELAY is old by then
// call this before a timed sequence: it forgets the old count and waits for a new period
void delay_sync(void)
{
    if(DELAY_MODE != DELAY_MODE_NONE)
    {
        LAST_DELAY = current_alarm_count();
        delay_wait();
    }
}

// these are convenience routines for setting the delay modes
void set_delay_mode_250ms(void)
{
   DELAY_MODE = DELAY_MODE_250MS;
   LAST_DELAY = ALARM_250MS_CONTEXT.alarm_count;
}

void set_delay_mode_100ms(void)
{
   DELAY_MODE = DELAY_MODE_100MS;
   LAST_DELAY = ALARM_100MS_CONTEXT.alarm_count;
}

void set_delay_mode_10ms(void)
{
   DELAY_MODE = DELAY_MODE_10MS;
   LAST_DELAY = ALARM_10MS_CONTEXT.alarm_count;
}

void set_delay_mode_1ms(void)
{
   DELAY_MODE = DELAY_MODE_1MS;
   LAST_DELAY = ALARM_1MS_CONTEXT.alarm_count;
}

void set_delay_mode_none(void)
{
   DELAY_MODE = DELAY_MODE_NONE;
}
