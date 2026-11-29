#include <ui.h>


void create_games_screen(){
  games_screen = lv_obj_create(NULL);

  lv_obj_t *btn1 =
      lv_btn_create(games_screen);

  lv_obj_set_size(btn1, 240, 60);

  lv_obj_align(
      btn1,
      LV_ALIGN_TOP_MID,
      0,
      30);

  lv_obj_t *txt1 =
      lv_label_create(btn1);

  lv_label_set_text(txt1,
                    "Cat Adventure");

  lv_obj_center(txt1);

  lv_obj_t *btn2 =
    lv_btn_create(games_screen);

  lv_obj_set_size(btn2, 240, 60);

  lv_obj_align(
      btn2,
      LV_ALIGN_TOP_MID,
      0,
      110);

  lv_obj_t *txt2 =
      lv_label_create(btn2);

  lv_label_set_text(txt2,
                    "Balloon Race");

  lv_obj_center(txt2);

}
