#include <ui.h>
#include "database.h"
#include "game_screen.h"

#define PRESSURE_MIN    0
#define PRESSURE_MAX    210

#define BALLOON_TOP     40
#define BALLOON_BOTTOM  120

lv_obj_t *timer_label;
lv_obj_t *score_label;
lv_obj_t *pressure_bar;
lv_obj_t *pressure_label;
lv_obj_t *balloon_img;
bool play = false;

GameSession latestSession = {0};
uint8_t timeLeft = 120;
float PSI = 0.0f;
lv_timer_t * timer;
lv_obj_t * bPlay;

static void event_cb(lv_event_t * e)
{
    lv_label_set_text(
        score_label,
        "Button Clocked");
}

static int16_t pressure_to_y(float pressure)
{
    if(pressure > PRESSURE_MAX)
        pressure = PRESSURE_MAX;

    return BALLOON_BOTTOM -
           ((pressure * (BALLOON_BOTTOM - BALLOON_TOP))
           / PRESSURE_MAX);
}

void create_games_screen(){


  games_screen = lv_obj_create(NULL);

   /*
     * SKY BACKGROUND
     */

    lv_obj_t *bg_img = lv_image_create(games_screen);
    lv_image_set_src(bg_img, "S:/assets/images/bg.bin");
    lv_obj_align(bg_img, LV_ALIGN_CENTER,0,0);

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

    // balloon_img =
    //     lv_gif_create(games_screen);
    //     lv_gif_set_color_format(balloon_img, LV_COLOR_FORMAT_ARGB8888);

    // lv_gif_set_src(balloon_img, "S:/assets/gifs/balloon.gif");
    // lv_obj_align(
    //     balloon_img,
    //     LV_ALIGN_CENTER,
    //     0,
    //     0);

    

    /*
     * PRESSURE BAR
     */

    pressure_bar =
        lv_bar_create(games_screen);

    lv_obj_set_size(
        pressure_bar,
        200,
        15);

    lv_obj_align(
        pressure_bar,
        LV_ALIGN_BOTTOM_LEFT,
        10,
        -10);

    lv_bar_set_range(
        pressure_bar,
        0,
        210);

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
        "42.0 cmH2O");

    lv_obj_align(
        pressure_label,
        LV_ALIGN_BOTTOM_RIGHT,
        -10,
        -8);

        /* Explicit width and height */
    bPlay = lv_button_create(games_screen);
    lv_obj_set_size(bPlay, 160, 48);
    lv_obj_align(bPlay, LV_ALIGN_CENTER,0,0);
    lv_obj_add_event_cb(bPlay, event_cb, LV_EVENT_CLICKED, (void*)3);
    lv_obj_t * playLabel = lv_label_create(bPlay);
    lv_label_set_text(playLabel, "Play");
    lv_obj_align(playLabel,LV_ALIGN_CENTER,0,0);
}

void my_timer(lv_timer_t * timer)
{
  timeLeft -=1;
  update_timer(timeLeft);
  PSI += 1;  
  update_pressure(PSI);

  if(timeLeft<=0){
    timeLeft=120;
  }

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
        "%.1f cmH2O",
        pressure);
    
    latestSession.avgPressure = pressure;

    // static int16_t current_y = BALLOON_BOTTOM;

    // int16_t target_y = pressure_to_y(pressure);

    // lv_anim_t a;
    // lv_anim_init(&a);

    // lv_anim_set_var(&a, balloon_img);
    // lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_y);

    // lv_anim_set_values(&a, current_y, target_y);

    // lv_anim_set_duration(&a, 250);

    // lv_anim_set_path_cb(&a, lv_anim_path_ease_out);

    // lv_anim_start(&a);

    // current_y = target_y;

}

void endGameNow() {
    saveGameSession(latestSession);
}

