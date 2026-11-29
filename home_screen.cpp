#include <home_screen.h>

void create_home_screen(){
  home_screen = lv_obj_create(NULL);

    lv_obj_t *title =
        lv_label_create(home_screen);

    lv_label_set_text(
        title,
        "Breathing Adventure");

    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0,
        20);

  create_navbar(home_screen);
}
