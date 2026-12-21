// ui.h

#ifndef UI_H
#define UI_H

#include <lvgl.h>

extern lv_obj_t *home_screen;
extern lv_obj_t *games_screen;
extern lv_obj_t *settings_screen;

void ui_init();
void create_navbar(lv_obj_t *parent);
void createGameStartMenu();

void updateSessionDetails();


#endif