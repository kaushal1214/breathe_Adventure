// home_screen.h
#include <ui.h>
#include <time.h>

#define CURRENT_TIME 1797936620

#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

void create_home_screen();

void update_lastSessionDetails();
void update_system_time(lv_timer_t * time);

#endif