#include <ui.h>
#include "database.h"

lv_obj_t *timer_label;
lv_obj_t *score_label;
lv_obj_t *pressure_bar;
lv_obj_t *pressure_label;

GameSession latestSession = {0};

void create_games_screen(){
  games_screen = lv_obj_create(NULL);

   /*
     * SKY BACKGROUND
     */

   lv_obj_set_style_bg_color(
        games_screen,
        lv_color_hex(0x6EC6FF),
        0);

    lv_obj_set_style_bg_opa(
        games_screen,
        LV_OPA_COVER,
        0);

    /*
     * MOUNTAINS
     */

    lv_obj_t *mountain_layer =
        lv_obj_create(games_screen);

    lv_obj_remove_style_all(
        mountain_layer);

    lv_obj_set_size(
        mountain_layer,
        500,
        70);

    lv_obj_align(
        mountain_layer,
        LV_ALIGN_BOTTOM_MID,
        0,
        -30);

    lv_obj_set_style_bg_color(
        mountain_layer,
        lv_color_hex(0x7CB342),
        0);

    lv_obj_set_style_bg_opa(
        mountain_layer,
        LV_OPA_80,
        0);
    
    /*
     * CLOUD LAYER
     */

    lv_obj_t *cloud_layer =
        lv_obj_create(games_screen);

    lv_obj_remove_style_all(
        cloud_layer);

    lv_obj_set_size(
        cloud_layer,
        500,
        120);

    lv_obj_align(
        cloud_layer,
        LV_ALIGN_TOP_MID,
        0,
        30);

    /*
     * SCORE
     */

    score_label =
        lv_label_create(games_screen);

    lv_label_set_text(
        score_label,
        LV_SYMBOL_OK " 0000");

    lv_obj_align(
        score_label,
        LV_ALIGN_TOP_LEFT,
        8,
        5);

    lv_obj_set_style_text_color(
        score_label,
        lv_color_white(),
        0);

    /*
     * TIMER
     */

    timer_label =
        lv_label_create(games_screen);

    lv_label_set_text(
        timer_label,
        "02:00");

    lv_obj_align(
        timer_label,
        LV_ALIGN_TOP_RIGHT,
        -8,
        5);

    lv_obj_set_style_text_color(
        timer_label,
        lv_color_white(),
        0);

     /*
     * BALLOON
     */

    lv_obj_t *balloon_img =
        lv_label_create(games_screen);

    // lv_image_set_src(
    //     balloon_img,
    //     "S:/images/balloon.bin");

    lv_label_set_text(
        balloon_img,
        LV_SYMBOL_GPS);

    lv_obj_set_pos(
        balloon_img,
        60,
        100);

    

    /*
     * PRESSURE BAR
     */

    pressure_bar =
        lv_bar_create(games_screen);

    lv_obj_set_size(
        pressure_bar,
        170,
        12);

    lv_obj_align(
        pressure_bar,
        LV_ALIGN_BOTTOM_LEFT,
        10,
        -10);

    lv_bar_set_range(
        pressure_bar,
        0,
        100);

    lv_bar_set_value(
        pressure_bar,
        50,
        LV_ANIM_OFF);
    
    /*
     * PRESSURE VALUE
     */

    pressure_label =
        lv_label_create(games_screen);

    lv_label_set_text(
        pressure_label,
        "42.0 kPa");

    lv_obj_align(
        pressure_label,
        LV_ALIGN_BOTTOM_RIGHT,
        -10,
        -8);

}

void update_score(uint16_t score)
{
    lv_label_set_text_fmt(
        score_label,
        LV_SYMBOL_OK " %04d",
        score);
    
    latestSession.score = score;
}

void update_timer(uint32_t sec_left)
{
    lv_label_set_text_fmt(
        timer_label,
        "%02d:%02d",
        sec_left / 60,
        sec_left % 60);
    
    latestSession.gameTime = 120 - sec_left;
}

void update_pressure(float pressure)
{
    lv_bar_set_value(
        pressure_bar,
        (int)pressure,
        LV_ANIM_ON);

    lv_label_set_text_fmt(
        pressure_label,
        "%.1f kPa",
        pressure);
    
    latestSession.avgPressure = pressure;
}

void endGameNow() {
    saveGameSession(latestSession);
}

