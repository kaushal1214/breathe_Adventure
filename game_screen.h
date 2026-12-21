// game_screen.h
#include <ui.h>
#include <mpx5050dp.h>
#include <math.h>

#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

extern lv_obj_t *score_label;
extern lv_obj_t *timer_label;
extern lv_obj_t *pressure_bar;
extern lv_obj_t *pressure_label;


void create_games_screen();
void update_score(lv_timer_t * score_timer);
void update_balloon_y(lv_timer_t *balloon);
void my_timer(lv_timer_t * timer);
void sensor_fetch(lv_timer_t *sensor);

void create_timers();
void remove_timers();

void endGameNow();

#endif