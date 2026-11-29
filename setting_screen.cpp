#include <ui.h>


void create_settings_screen(){
settings_screen = lv_obj_create(NULL);

lv_obj_t *sw =
    lv_switch_create(settings_screen);

lv_obj_align(
    sw,
    LV_ALIGN_CENTER,
    0,
    -20);

lv_obj_t *lbl =
    lv_label_create(settings_screen);

lv_label_set_text(lbl,
                  "Sound");

lv_obj_align_to(
    lbl,
    sw,
    LV_ALIGN_OUT_TOP_MID,
    0,
    -5);

create_navbar(settings_screen);
}