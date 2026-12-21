#include <cmath>
#include <ui.h>
#include <database.h>
#include "game_screen.h"


#define BALLOON_TOP     50
#define BALLOON_BOTTOM  100

#define START_GAME 3
#define CALIBRATE 4
#define CONTINUTE_GAME 5
#define STOP_GAME 6

// Normal Pressure Maintened without strain
#define CEP 15

// 30% of the Calculated MEP based on Gender and Age
#define TEP 20
uint8_t PRESSURE_MAX = CEP;
#define PRESSURE_MIN    0


// Pressure value binding
static bool inited = false;
static lv_style_t style_bar_track;
static lv_style_t style_bar_indicator;

lv_obj_t *timer_label;
lv_obj_t *score_label;
lv_obj_t *pressure_bar;
lv_obj_t *pressure_label;
lv_obj_t *balloon_img;
bool play = false;

static lv_subject_t * game_timeLeft;
static lv_obj_t *bg_img;
static char buf[17];
static char prev_buf[17];

GameSession latestSession = {0};
uint8_t timeLeft = 120;
uint8_t SCORE_MARGIN = CEP;
uint8_t game_score = 0;
uint8_t pressure;

// Remove them after Game End
lv_obj_t * endGame_C;
lv_obj_t *game_img ;
lv_timer_t * timer1;
lv_timer_t * timer2;
lv_timer_t * timer3;
lv_timer_t * timer4;

static void event_cb(lv_event_t * e)
{
    uint32_t id = (uint32_t)lv_event_get_user_data(e);
    Serial.println("//////////////// Button Event called: ");
    Serial.print(id);
    if(id==START_GAME) {
        // Play the game 
        // 1. Start the timer 3...2...1....
            // Write logic to start the game now
        lv_obj_del(bg_img);

        game_score = 0;
        timeLeft = 120;

        if(!inited) {
            game_timeLeft = lv_subject_create(LV_SUBJECT_TYPE_STRING);
            lv_subject_set_string_buffer_static(game_timeLeft, buf, prev_buf, sizeof(buf));
            lv_subject_set_string(game_timeLeft, "Time Left: 02:00");

            lv_style_init(&style_bar_track);
            lv_style_init(&style_bar_indicator);
            lv_style_set_bg_image_src(&style_bar_track, "S:/assets/images/bar_main.bin");
            lv_style_set_bg_opa(&style_bar_track, 0);
            lv_style_set_radius(&style_bar_track, 0);
            lv_style_set_bg_image_src(&style_bar_indicator, "S:/assets/images/bar.bin");
            lv_style_set_bg_opa(&style_bar_indicator, 0);
            lv_style_set_radius(&style_bar_indicator, 0);

            inited = true;
        }

        game_img = lv_image_create(games_screen);
        lv_image_set_src(game_img, "S:/assets/images/bg.bin");
        lv_obj_align(game_img, LV_ALIGN_CENTER,0,0);

        /*
        * SCORE
        */

        score_label = lv_label_create(game_img);
        lv_obj_set_style_text_font(score_label, LV_FONT_DEFAULT_MONTSERRAT_14, LV_PART_MAIN);
        lv_obj_set_style_text_color(score_label,lv_color_white(),0);
        lv_obj_align(score_label,LV_ALIGN_TOP_LEFT,8,2);
        lv_label_set_text(score_label, "Score: 0000");

        /*
        * TIMER
        */

        timer_label = lv_label_create(game_img);
        lv_obj_set_style_text_font(timer_label, LV_FONT_DEFAULT_MONTSERRAT_14, LV_PART_MAIN);
        lv_label_bind_text(timer_label, game_timeLeft, NULL);
        // lv_label_set_text( timer_label,"Time Left: 02:00");
        lv_obj_align(timer_label,LV_ALIGN_TOP_RIGHT,-10,0);
        lv_obj_set_style_text_color(timer_label,lv_color_white(),0);

        /*
        * BALLOON
        */
        balloon_img = lv_image_create(game_img);
        lv_image_set_src(balloon_img, "S:/assets/images/balloon_tiny.bin");
        lv_obj_align(balloon_img,LV_ALIGN_TOP_MID,0,45);

        
        /*
        * PRESSURE BAR
        */

        pressure_bar =
            lv_bar_create(game_img);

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
            CEP);

        lv_bar_set_value(
            pressure_bar,
            50,
            LV_ANIM_OFF);
       

        lv_obj_add_style(pressure_bar, &style_bar_track, LV_PART_MAIN);
        lv_obj_add_style(pressure_bar, &style_bar_indicator, LV_PART_INDICATOR);
        /*
        * PRESSURE VALUE
        */

        pressure_label =
            lv_label_create(game_img);
            lv_obj_set_style_text_font(pressure_label, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);

        lv_label_set_text(
            pressure_label,
            "42.0 cmH2O");

        lv_obj_align(
            pressure_label,
            LV_ALIGN_BOTTOM_RIGHT,
            -10,
            -8);

        create_timers();
        

    } else if (id==CALIBRATE){
        // Calibrate the Pressure Values
        // Create screen to Gauage meter and Instruction Panel
        // Write Fxn to enable Non-zero pressure values (remove from the trailing zeros)
        // Write logic to capture Min Expiratory Pressure and Max. Expiratory Pressure and Avg. Pressure
            // Instruction Panel
                // 1. Take deep breaths and relax
                // 2. Put the venturi setup in your mouth
                // 3. Blow the air whenever ready
        // Run the measurement only for 3 Seconds

    } else if(id==CONTINUTE_GAME) {
        // Restart the game 
        timeLeft = 120;

        lv_obj_del(endGame_C);
        create_timers();

    } else if(id==STOP_GAME){
        // Close the game and switch to Dashboard
        lv_obj_del(game_img);
        lv_obj_del(endGame_C);       
        updateSessionDetails(); 
        lv_scr_load_anim(
                home_screen,
                LV_SCR_LOAD_ANIM_FADE_IN,
                100,
                0,
                false);
    }
    
}

static int16_t pressure_to_y(int pressure)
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
    bg_img = lv_image_create(games_screen);
    lv_image_set_src(bg_img, "S:/assets/images/balloon_flight_gs_tiny.bin");
    lv_obj_align(bg_img, LV_ALIGN_CENTER,0,0);

        /* Explicit width and height */
    lv_obj_t * bPlay = lv_button_create(bg_img);
    lv_obj_set_size(bPlay, 100, 48);
    lv_obj_set_style_bg_color(bPlay, lv_color_hex(0xff0000), 0);
    lv_obj_align(bPlay, LV_ALIGN_CENTER,0,10);
    lv_obj_add_event_cb(bPlay, event_cb, LV_EVENT_CLICKED, (void*)START_GAME);
    lv_obj_t * playLabel = lv_label_create(bPlay);
    lv_label_set_text(playLabel, "Start Game");
    lv_obj_align(playLabel,LV_ALIGN_CENTER,0,0);

    lv_obj_t *bConfig = lv_button_create(bg_img);
    lv_obj_set_size(bConfig, 80, 24);
    lv_obj_set_style_bg_color(bConfig, lv_color_hex(0x000000), 0);
    lv_obj_align(bConfig, LV_ALIGN_CENTER,0,50);
    lv_obj_add_event_cb(bConfig, event_cb, LV_EVENT_CLICKED, (void*)CALIBRATE);
    lv_obj_t * calLabel = lv_label_create(bConfig);
    lv_label_set_text(calLabel, "Calibrate");
    lv_obj_align(calLabel,LV_ALIGN_CENTER,0,0);
}



void my_timer(lv_timer_t * time)
{
        timeLeft -=1;
        char str[17]; 
        sprintf(str, "Time Left: %02d:%02d", timeLeft / 60,timeLeft % 60);
        lv_subject_set_string(game_timeLeft, str);

        // Logic to change the limit 
        if(timeLeft > 95 || (timeLeft > 55 && timeLeft < 75 ) || (timeLeft < 15)){
            // Relax breathing for 3 Sessions
            // Session 1: at the beginning for 15 Seconds
            // Session 2: After 35 Seconds
            // Intense Training; Multiple by 2 as the Pressure Bar show Green color to the mid value, which is the target for user
            lv_bar_set_range(
            pressure_bar,
            0,
            CEP*2);
            PRESSURE_MAX = CEP*2;

            // This is the margin to calculate score if user is near to this value
            SCORE_MARGIN = CEP;
        } else {
            // Intense Training; Multiple by 2 as the Pressure Bar show Green color to the mid value, which is the target for user
            lv_bar_set_range(
            pressure_bar,
            0,
            TEP*2);

            PRESSURE_MAX = TEP*2;

            
            // This is the margin to calculate score if user is near to this value
            SCORE_MARGIN = TEP;
        }
        
        if(timeLeft<=0){
            timeLeft = 120;
            endGameNow();
        }
}

void update_score(lv_timer_t * score_timer)
{
    // Write Logic to increase the score only when the measured pressure is in GREEN_RANGE
        // Bind the score value with LVGL Subject
    lv_label_set_text_fmt(
        score_label,
        "Score: %04d",
        game_score);
}


void sensor_fetch(lv_timer_t *sensor){

   float cmH20 = readPressure(SENSOR_PIN);

   pressure = (int)ceil(cmH20);

   float avg_pressure = latestSession.avgPressure ;

   if(avg_pressure == 0 ){
    avg_pressure = pressure;
   } else {
    avg_pressure +=pressure;
    avg_pressure = avg_pressure/2;
   }

   if(abs(pressure - SCORE_MARGIN)<4) {
        game_score +=1;
   } 

    
   lv_bar_set_value(
        pressure_bar,
        pressure,
        LV_ANIM_ON);

    lv_label_set_text_fmt(
        pressure_label,
        "%2d cmH2O",
        pressure);
    
    latestSession.avgPressure = avg_pressure;
     
}

void update_balloon_y(lv_timer_t *balloon) {
    
    static int16_t current_y = BALLOON_BOTTOM;

    int16_t target_y = pressure_to_y(pressure);

    lv_anim_t a;
    lv_anim_init(&a);

    lv_anim_set_var(&a, balloon_img);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_y);

    lv_anim_set_values(&a, current_y, target_y);

    lv_anim_set_duration(&a, 250);

    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);

    lv_anim_start(&a);

    current_y = target_y;

}

void create_timers(){
       timer1 = lv_timer_create(my_timer,150,NULL);
       timer2 =  lv_timer_create(sensor_fetch,100,NULL);
       timer3 =  lv_timer_create(update_balloon_y,110,NULL);
       timer4 =  lv_timer_create(update_score,105,NULL);
}

void remove_timers(){
    lv_timer_del(timer1);
    lv_timer_del(timer2);
    lv_timer_del(timer3);
    lv_timer_del(timer4);
}

void endGameNow() {

    
    remove_timers();
    // Create panel for Game End Session details
    endGame_C = lv_obj_create(games_screen);
    lv_obj_set_size(endGame_C, 200, 100);
    lv_obj_set_scrollbar_mode(endGame_C, LV_SCROLLBAR_MODE_OFF);
    lv_obj_align(endGame_C, LV_ALIGN_CENTER, 0,0);
    lv_obj_set_style_radius(endGame_C, 20,0);
    lv_obj_set_style_bg_color(endGame_C, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_bg_opa(endGame_C, LV_OPA_70, 0);

    lv_obj_t * scoreLabel = lv_label_create(endGame_C);
     lv_obj_set_style_text_font(scoreLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
     // -1 added to balance the last score mismatch
    latestSession.score = game_score-1;    
    lv_label_set_text_fmt(scoreLabel,"Score: %04d",latestSession.score);
    lv_obj_align(scoreLabel,LV_ALIGN_TOP_LEFT,0,8);

    lv_obj_t * pLabel = lv_label_create(endGame_C);
    lv_obj_set_style_text_font(pLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
    lv_label_set_text_fmt(pLabel,"Avg. P: %.2f cmH20",latestSession.avgPressure);
    lv_obj_align(pLabel,LV_ALIGN_TOP_MID,0,-10);
 
    lv_obj_t * gameLabel = lv_label_create(endGame_C);
     lv_obj_set_style_text_font(gameLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
     latestSession.gameTime +=120;
    lv_label_set_text_fmt(gameLabel,"Time: %04d s",latestSession.gameTime);
    lv_obj_align(gameLabel,LV_ALIGN_TOP_RIGHT,0,8);


    lv_obj_t * continueLabel = lv_label_create(endGame_C);
     lv_obj_set_style_text_font(continueLabel, LV_FONT_DEFAULT_MONTSERRAT_16, LV_PART_MAIN);
    lv_label_set_text(continueLabel, "Continue ?");
    lv_obj_align(continueLabel,LV_ALIGN_CENTER,0,0);


    lv_obj_t *bYes = lv_button_create(endGame_C);
    lv_obj_set_size(bYes, 44, 24);
    lv_obj_set_style_bg_color(bYes, lv_color_hex(0x00ff00), 0);
    lv_obj_align(bYes, LV_ALIGN_BOTTOM_LEFT,10,0);
    lv_obj_add_event_cb(bYes, event_cb, LV_EVENT_CLICKED, (void*)CONTINUTE_GAME);
    lv_obj_t * yesLabel = lv_label_create(bYes);
    lv_label_set_text(yesLabel, "Yes");
    lv_obj_align(yesLabel,LV_ALIGN_CENTER,0,0);

    lv_obj_t *bNo = lv_button_create(endGame_C);
    lv_obj_set_size(bNo, 44, 24);
    lv_obj_set_style_bg_color(bNo, lv_color_hex(0xff0000), 0);
    lv_obj_align(bNo, LV_ALIGN_BOTTOM_RIGHT,-10,0);
    lv_obj_add_event_cb(bNo, event_cb, LV_EVENT_CLICKED, (void*)STOP_GAME);
    lv_obj_t * noLabel = lv_label_create(bNo);
    lv_label_set_text(noLabel, "No");
    lv_obj_align(noLabel,LV_ALIGN_CENTER,0,0);


    saveGameSession(latestSession);
}

