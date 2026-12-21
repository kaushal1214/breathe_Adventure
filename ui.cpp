// ui.cpp

#include "ui.h"
#include "home_screen.h"
#include "game_screen.h"
#include "setting_screen.h"

lv_obj_t *home_screen;
lv_obj_t *games_screen;
lv_obj_t *settings_screen;

static void nav_event_cb(lv_event_t *e)
{
    uint32_t id = (uint32_t)lv_event_get_user_data(e);

    switch(id)
    {
        case 0:
            lv_scr_load_anim(
                home_screen,
                LV_SCR_LOAD_ANIM_MOVE_RIGHT,
                200,
                0,
                false);
            break;

        case 1:
            create_games_screen();
            lv_scr_load_anim(
                games_screen,
                LV_SCR_LOAD_ANIM_FADE_ON,
                200,
                0,
                false);
            break;

        case 2:
            lv_scr_load_anim(
                settings_screen,
                LV_SCR_LOAD_ANIM_FADE_ON,
                200,
                0,
                false);
            break;
    }
}

void create_navbar(lv_obj_t *parent)
{
    lv_obj_t *nav = lv_obj_create(parent);

    lv_obj_set_size(nav, 320, 40);
    lv_obj_align(nav, LV_ALIGN_BOTTOM_MID, 0, 0);

    lv_obj_set_style_radius(nav, 0, 0);

    lv_obj_t *btn1 = lv_btn_create(nav);
    lv_obj_align(btn1, LV_ALIGN_LEFT_MID, 5, 0);

    lv_obj_t *label1 = lv_label_create(btn1);
    lv_label_set_text(label1, LV_SYMBOL_HOME " Home");
    lv_obj_center(label1);

    lv_obj_add_event_cb(
        btn1,
        nav_event_cb,
        LV_EVENT_CLICKED,
        (void*)0);

    lv_obj_t *btn2 = lv_btn_create(nav);
    lv_obj_align(btn2, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *label2 = lv_label_create(btn2);
    lv_label_set_text(label2, LV_SYMBOL_PLAY " Games");
    lv_obj_center(label2);

    lv_obj_add_event_cb(
        btn2,
        nav_event_cb,
        LV_EVENT_CLICKED,
        (void*)1);

    lv_obj_t *btn3 = lv_btn_create(nav);
    lv_obj_align(btn3, LV_ALIGN_RIGHT_MID, -5, 0);

    lv_obj_t *label3 = lv_label_create(btn3);
    lv_label_set_text(label3, LV_SYMBOL_SETTINGS " Setup");
    lv_obj_center(label3);

    lv_obj_add_event_cb(
        btn3,
        nav_event_cb,
        LV_EVENT_CLICKED,
        (void*)2);
}

void createGameStartMenu(){
    create_games_screen();
}

void updateSessionDetails() {
    // Call inside Home Page to update the sessions Details
    update_lastSessionDetails();
}

void ui_init()
{
    create_home_screen();
    create_settings_screen();

    lv_scr_load(home_screen);
}