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


static void event_cb(lv_event_t * e)
{
    // Write logic to start the game now
    lv_obj_t *game_img = lv_image_create(games_screen);
    lv_image_set_src(game_img, "S:/assets/images/bg.bin");
    lv_obj_align(game_img, LV_ALIGN_CENTER,0,0);

     /*
     * SCORE
     */

    score_label = lv_label_create(games_screen);
    lv_obj_set_style_text_font(score_label, LV_FONT_DEFAULT_MONTSERRAT_14, LV_PART_MAIN);
    lv_obj_set_style_text_color(score_label,lv_color_white(),0);
    lv_obj_align(score_label,LV_ALIGN_TOP_LEFT,8,2);
    lv_label_set_text(score_label, "Score: 0000");

    /*
     * TIMER
     */

    timer_label = lv_label_create(games_screen);
    lv_obj_set_style_text_font(timer_label, LV_FONT_DEFAULT_MONTSERRAT_14, LV_PART_MAIN);
    lv_label_set_text( timer_label,"Time Left: 02:00");
    lv_obj_align(timer_label,LV_ALIGN_TOP_RIGHT,-10,0);
    lv_obj_set_style_text_color(timer_label,lv_color_white(),0);

      /*
     * BALLOON
     */
    balloon_img = lv_image_create(games_screen);
    lv_image_set_src(balloon_img, "S:/assets/images/balloon_tiny.bin");
    lv_obj_align(balloon_img,LV_ALIGN_CENTER,0,25);

    timer = lv_timer_create(my_timer, 1000,  NULL);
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
     * Game Start Screen
     */
    lv_obj_t *bg_img = lv_image_create(games_screen);
    lv_image_set_src(bg_img, "S:/assets/images/balloon_flight_gs_tiny.bin");
    lv_obj_align(bg_img, LV_ALIGN_CENTER,0,0);

    /*
     * PRESSURE BAR
     */

    // pressure_bar =
    //     lv_bar_create(games_screen);

    // lv_obj_set_size(
    //     pressure_bar,
    //     200,
    //     15);

    // lv_obj_align(
    //     pressure_bar,
    //     LV_ALIGN_BOTTOM_LEFT,
    //     10,
    //     -10);

    // lv_bar_set_range(
    //     pressure_bar,
    //     0,
    //     210);

    // lv_bar_set_value(
    //     pressure_bar,
    //     50,
    //     LV_ANIM_OFF);
    
    /*
     * PRESSURE VALUE
     */

    // pressure_label =
    //     lv_label_create(games_screen);

    // lv_label_set_text(
    //     pressure_label,
    //     "42.0 cmH2O");

    // lv_obj_align(
    //     pressure_label,
    //     LV_ALIGN_BOTTOM_RIGHT,
    //     -10,
    //     -8);

        /* Explicit width and height */
    lv_obj_t * bPlay = lv_button_create(bg_img);
    lv_obj_set_size(bPlay, 100, 48);
    lv_obj_set_style_bg_color(bPlay, lv_color_hex(0xff0000), 0);
    lv_obj_align(bPlay, LV_ALIGN_CENTER,0,10);
    lv_obj_add_event_cb(bPlay, event_cb, LV_EVENT_CLICKED, (void*)3);
    lv_obj_t * playLabel = lv_label_create(bPlay);
    lv_label_set_text(playLabel, "Start Game");
    lv_obj_align(playLabel,LV_ALIGN_CENTER,0,0);

    lv_obj_t *bConfig = lv_button_create(bg_img);
    lv_obj_set_size(bConfig, 80, 24);
    lv_obj_set_style_bg_color(bConfig, lv_color_hex(0x000000), 0);
    lv_obj_align(bConfig, LV_ALIGN_CENTER,0,50);
    lv_obj_add_event_cb(bConfig, event_cb, LV_EVENT_CLICKED, (void*)0);
    lv_obj_t * calLabel = lv_label_create(bConfig);
    lv_label_set_text(calLabel, "Calibrate");
    lv_obj_align(calLabel,LV_ALIGN_CENTER,0,0);
}

void my_timer(lv_timer_t * time)
{
  timeLeft -=1;
  update_timer(timeLeft);
  //PSI += 1;  
  // update_pressure(PSI);

  if(timeLeft<=0){
    lv_timer_del(timer);
    endGameNow();
  }

}

void update_score(uint16_t score)
{
    lv_label_set_text_fmt(
        score_label,
        "Score: %04d",
        score);
    
    latestSession.score = score;
}

void update_timer(uint32_t sec_left)
{
    lv_label_set_text_fmt(
        timer_label,
        "Time Left: %02d:%02d",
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

}

void endGameNow() {
    // Create panel for Game End Session details
    lv_obj_t * endGame_C = lv_obj_create(games_screen);
    lv_obj_set_size(endGame_C, 200, 100);
    lv_obj_set_scrollbar_mode(endGame_C, LV_SCROLLBAR_MODE_OFF);
    lv_obj_align(endGame_C, LV_ALIGN_CENTER, 0,0);
    lv_obj_set_style_radius(endGame_C, 20,0);
    lv_obj_set_style_bg_color(endGame_C, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_bg_opa(endGame_C, LV_OPA_70, 0);
    // saveGameSession(latestSession);
}

