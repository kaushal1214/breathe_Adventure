#include <home_screen.h>
#include <database.h>

#define ACCENT lv_color_hex(0x6366f1)

#define CONTAINER_Y 75
GameSession lastSession = {0};
lv_obj_t * lastSession_C;
lv_obj_t * lastSession_time_label;
lv_obj_t * lastSession_p_label;
lv_obj_t * lastSession_score_label;
lv_obj_t * arc_1;
lv_obj_t * label_4 ;
lv_obj_t * time_label ;
lv_obj_t * label_date;
int64_t systemTime = CURRENT_TIME;

static lv_subject_t * game_timeLeft;

static void play_event_cb(lv_event_t *e) {

  uint32_t id = (uint32_t)lv_event_get_user_data(e);
  if(id==0){
    createGameStartMenu();
    lv_scr_load_anim(
                  games_screen,
                  LV_SCR_LOAD_ANIM_OVER_LEFT,
                  100,
                  0,
                  false);
  } else if(id==1){
    lv_scr_load_anim(
                settings_screen,
                LV_SCR_LOAD_ANIM_OVER_LEFT,
                200,
                0,
                false);
  }
}

void create_home_screen(){

  static lv_style_t style_framed;
  static bool inited = false;

   if(!inited) {
        lv_style_init(&style_framed);
        lv_style_set_radius(&style_framed, 20);
        lv_style_set_bg_opa(&style_framed, LV_OPA_80);
        lv_style_set_bg_color(&style_framed, lv_color_hex(0xffffff));
        inited = true;
    }

  home_screen = lv_obj_create(NULL);
  // 0x27BCF2
  // #0EB4F1
  lv_obj_set_style_bg_color(
        home_screen,
        lv_color_hex(0x0EB4F1),
        0);

  lv_obj_t *bg_img = lv_image_create(home_screen);
    lv_image_set_src(bg_img, "S:/assets/images/home_bg.bin");
    lv_obj_align(bg_img, LV_ALIGN_CENTER,0,12);

    // User Logo
    lv_obj_t *user_img = lv_image_create(home_screen);
    lv_image_set_src(user_img, "S:/assets/images/user_tiny.bin");
    lv_obj_align(user_img, LV_ALIGN_TOP_LEFT,5,5);

    lv_obj_t * label_user = lv_label_create(home_screen);
    lv_obj_align(label_user, LV_ALIGN_TOP_LEFT, 33, 5);
    lv_label_set_text(label_user, "Hello, \nJohn Doe");

    lv_obj_t * label_msg = lv_label_create(home_screen);
    lv_obj_align(label_msg, LV_ALIGN_TOP_LEFT, 33, 35);
    lv_obj_set_style_text_font(label_msg, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(label_msg, "Stronger Breaths, Brighter Days!");

    // Create panel for Today's target
    uint64_t totalSeconds = 0;
    bool foundTime = getTotalGameTime(totalSeconds);

    lv_obj_t * todayGoal_C = lv_obj_create(home_screen);
    lv_obj_set_size(todayGoal_C, 110, 80);
    lv_obj_set_scrollbar_mode(todayGoal_C, LV_SCROLLBAR_MODE_OFF);
    lv_obj_align(todayGoal_C, LV_ALIGN_LEFT_MID, 5, CONTAINER_Y);
    lv_obj_add_style(todayGoal_C, &style_framed, 0);

    lv_obj_t * todayGoal_label = lv_label_create(todayGoal_C);
    lv_obj_align(todayGoal_label, LV_ALIGN_TOP_MID, 0,-10);
    lv_obj_set_style_text_font(todayGoal_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(todayGoal_label, LV_SYMBOL_BELL " Today`s Goal");

    if(foundTime) {
      uint8_t practicedMin = totalSeconds/60;

      if(practicedMin>10){
        practicedMin = 10;
      }
      arc_1 = lv_arc_create(todayGoal_C);
      lv_obj_align(arc_1, LV_ALIGN_LEFT_MID, -6,10);
      // Set background arc width
      lv_obj_set_style_arc_color(arc_1, lv_color_hex(0x04431B), LV_PART_MAIN);
      lv_obj_set_style_arc_width(arc_1, 10, LV_PART_MAIN);

      uint8_t perAchieved = (practicedMin * 100) / 10;
      // Set indicator arc width
      lv_obj_set_style_arc_color(arc_1, lv_color_hex(0x27F271), LV_PART_INDICATOR);
      lv_obj_set_style_arc_width(arc_1, 8, LV_PART_INDICATOR);
      lv_obj_set_size(arc_1, 50, 50);
      lv_arc_set_value(arc_1, perAchieved);
      label_4 = lv_label_create(arc_1);
      lv_obj_set_align(label_4, LV_ALIGN_CENTER);
      lv_obj_set_style_text_font(label_4, LV_FONT_DEFAULT_MONTSERRAT_8, LV_PART_MAIN);
      lv_label_set_text_fmt(label_4, "%2d %%",perAchieved);

      time_label = lv_label_create(todayGoal_C);
      lv_obj_align(time_label, LV_ALIGN_RIGHT_MID,0,0);
      lv_obj_set_style_text_font(time_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
      lv_obj_set_style_text_align(time_label, LV_TEXT_ALIGN_CENTER, 0);
      lv_label_set_text_fmt(time_label, "%d / 10 \nMin",practicedMin);
    } else {
      time_label = lv_label_create(todayGoal_C);
      lv_obj_align(time_label, LV_ALIGN_RIGHT_MID,0,0);
      lv_obj_set_style_text_font(time_label, LV_FONT_DEFAULT_MONTSERRAT_14, LV_PART_MAIN);
      lv_obj_set_style_text_align(time_label, LV_TEXT_ALIGN_CENTER, 0);
      lv_label_set_text(time_label, "Click Play");
    }

      // 1. Write fxn to get time spent on all sessions for today (assume for all sessoions)
    

      // 2. Convert it in to minutes and show the gauge meter
    lastSession_C = lv_obj_create(home_screen);
    lv_obj_set_size(lastSession_C, 110, 80);
    lv_obj_set_scrollbar_mode(lastSession_C, LV_SCROLLBAR_MODE_OFF);
    lv_obj_align(lastSession_C, LV_ALIGN_CENTER, 15, CONTAINER_Y);
    lv_obj_add_style(lastSession_C, &style_framed, 0);

    lv_obj_t * lastSession_label = lv_label_create(lastSession_C);
    lv_obj_align(lastSession_label, LV_ALIGN_TOP_MID, 0,-10);
    lv_obj_set_style_text_font(lastSession_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(lastSession_label, LV_SYMBOL_LIST " Last Session");

    bool success = getLatestSession(lastSession);
    if(success) {
    lastSession_time_label = lv_label_create(lastSession_C);
    lv_obj_align(lastSession_time_label, LV_ALIGN_LEFT_MID, -8,-15);
    lv_obj_set_style_text_font(lastSession_time_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text_fmt(lastSession_time_label, LV_SYMBOL_OK " %02d Minutes",lastSession.gameTime/60);

    lastSession_p_label = lv_label_create(lastSession_C);
    lv_obj_align(lastSession_p_label, LV_ALIGN_LEFT_MID, -8,0);
    lv_obj_set_style_text_font(lastSession_p_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text_fmt(lastSession_p_label, LV_SYMBOL_OK " Avg. P: %.2f cmH20",lastSession.avgPressure);

    lastSession_score_label = lv_label_create(lastSession_C);
    lv_obj_align(lastSession_score_label, LV_ALIGN_LEFT_MID, -8,15);
    lv_obj_set_style_text_font(lastSession_score_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text_fmt(lastSession_score_label, LV_SYMBOL_OK " Best Score: %04d", lastSession.score);
    } 
    else {
      lv_obj_t * nolastSession_p_label = lv_label_create(lastSession_C);
      lv_obj_align(nolastSession_p_label, LV_ALIGN_CENTER,0,0);
      lv_obj_set_style_text_font(nolastSession_p_label, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
      lv_label_set_text(nolastSession_p_label, "No data to show!");
    }
     
    // Put a button to practice the excersise
    lv_obj_t * bPlay = lv_button_create(home_screen);
    lv_obj_set_size(bPlay, 65, 70);
    lv_obj_set_style_bg_color(bPlay, lv_color_hex(0x27F271), 0);
    lv_obj_add_event_cb(
        bPlay,
        play_event_cb,
        LV_EVENT_CLICKED,
        (void*)0);
    lv_obj_t * bLabel = lv_label_create(bPlay);
    lv_obj_align(bPlay, LV_ALIGN_RIGHT_MID, -15, CONTAINER_Y);
    lv_obj_set_align(bLabel, LV_ALIGN_CENTER);
    lv_obj_set_style_text_align(bLabel, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(bLabel, LV_SYMBOL_PLAY " \nPLAY");

    
    // Battery Label
    lv_obj_t * label_battery = lv_label_create(home_screen);
    lv_obj_align(label_battery, LV_ALIGN_TOP_RIGHT, -60, 2);
    lv_label_set_text(label_battery, LV_SYMBOL_BATTERY_FULL);

    lv_obj_t * label_batteryLevel = lv_label_create(home_screen);
    lv_obj_align(label_batteryLevel, LV_ALIGN_TOP_RIGHT, -59, 13);
    lv_obj_set_style_text_font(label_batteryLevel, LV_FONT_DEFAULT_MONTSERRAT_8, LV_PART_MAIN);
    lv_label_set_text(label_batteryLevel, "92%");

    // Time and Date
    label_date = lv_label_create(home_screen);
    lv_obj_align(label_date, LV_ALIGN_TOP_RIGHT, -5, 3);
    lv_obj_set_style_text_font(label_date, LV_FONT_DEFAULT_MONTSERRAT_8, LV_PART_MAIN);
    lv_label_set_text(label_date, "03.02.2026\n13:20 PM");
    lv_timer_create(update_system_time,1000,NULL);

    // Settings Button
    lv_obj_t * bSetting = lv_button_create(home_screen);
    lv_obj_set_size(bSetting, 15, 15);
    lv_obj_set_style_bg_color(bSetting, lv_color_hex(0x0EB4F1), 0);
    lv_obj_align(bSetting, LV_ALIGN_TOP_RIGHT, -85, 3);
    lv_obj_t * bSettingLabel = lv_label_create(bSetting);
    lv_obj_set_style_text_font(bSettingLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
    lv_obj_set_align(bSettingLabel, LV_ALIGN_CENTER);
    lv_label_set_text(bSettingLabel, LV_SYMBOL_SETTINGS " ");
    lv_obj_add_event_cb(
        bSetting,
        play_event_cb,
        LV_EVENT_CLICKED,
        (void*)1);

    // Put HSHL LOGO at the bottom with copywright at symbol  

}




void update_lastSessionDetails(){
  // Create panel for Last Session details
    bool success = getLatestSession(lastSession);
    if(success){
      lv_label_set_text_fmt(lastSession_time_label, LV_SYMBOL_OK " %02d Minutes",lastSession.gameTime/60);
      lv_label_set_text_fmt(lastSession_p_label, LV_SYMBOL_OK " Avg. P: %.2f cmH20",lastSession.avgPressure);
      lv_label_set_text_fmt(lastSession_score_label, LV_SYMBOL_OK " Best Score: %04d", lastSession.score);
    }

    uint64_t totalSeconds = 0;
    bool foundTime = getTotalGameTime(totalSeconds);
    if(foundTime){
      uint8_t practicedMin = totalSeconds / 60;
      if(practicedMin <= 10) {
        uint8_t perAchieved = (practicedMin * 100) / 10;
        lv_arc_set_value(arc_1, perAchieved);
        lv_label_set_text_fmt(label_4, "%2d %%",perAchieved);
        lv_label_set_text_fmt(time_label, "%d / 10 \nMin",practicedMin);
      }
    }

}

void update_system_time(lv_timer_t * time){
  systemTime++;
  time_t currentTime = (time_t)systemTime;
  struct tm* ptr = localtime(&currentTime);
  char buffer[27];
  strftime(buffer, sizeof(buffer), "%d, %m %Y\n%H:%M %p",ptr);
  lv_label_set_text_fmt(label_date, buffer);

}

