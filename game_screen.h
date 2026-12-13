// game_screen.h
#include <ui.h>

#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

extern lv_obj_t *score_label;
extern lv_obj_t *timer_label;
extern lv_obj_t *pressure_bar;
extern lv_obj_t *pressure_label;


void create_games_screen();
void update_score(uint16_t score);
void update_timer(uint32_t sec_left);
void update_pressure(float pressure);
void my_timer(lv_timer_t * timer);

void endGameNow();

#endif