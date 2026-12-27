#include <ui.h>
#include <setting_screen.h>
#include <database.h>

#define labelY -80
#define B_PLUS 1
#define B_MINUS 2
#define C_MALE 3
#define C_FEMALE 4

UserProfile userProfile;

lv_obj_t * kb;
lv_obj_t *userLabel;
lv_obj_t *my_textarea;
lv_obj_t *userAgeLabel;
lv_obj_t * femaleCheck;
lv_obj_t * maleCheck; 
lv_obj_t * saveLabel;

uint8_t userAgeVariable = 28;

static void button_event_cb(lv_event_t * e) {
    uint32_t id = (uint32_t)lv_event_get_user_data(e);

    if(id == 1) {

        //Save the user profile button clicked
        bool save = saveUserProfile(userProfile);
        if(save){
            lv_label_set_text_fmt(saveLabel, LV_SYMBOL_OK " %s",languageFile["save"].as<String>());
        }
    } else if(id == 2){

        // Cancel button clicked
        lv_scr_load_anim(
                home_screen,
                LV_SCR_LOAD_ANIM_MOVE_RIGHT,
                100,
                0,
                false);
    }
}

static void dropdown_event_cb(lv_event_t * e)
{
    lv_obj_t * dd = lv_event_get_target_obj(e);
    uint16_t idx = lv_dropdown_get_selected(dd);
    userProfile.language = idx;
}

static void event_cb(lv_event_t * e){
    uint32_t id = (uint32_t)lv_event_get_user_data(e);

    if(id==B_MINUS){
        // Subtract the age here
        
        if(userAgeVariable>17){
            userAgeVariable--;
        }
    } else if(id==B_PLUS){
        // Add the image here

        if(userAgeVariable<70){
            userAgeVariable++;
        }
    }

    lv_label_set_text_fmt(userAgeLabel, "%d",userAgeVariable);
    userProfile.age = userAgeVariable;

}

static void textarea_event_cb(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target_obj(e);
    if(lv_event_get_code(e) == LV_EVENT_VALUE_CHANGED)
    {
        const char *text = lv_textarea_get_text(ta);
        lv_label_set_text(userLabel, text);

        strncpy(userProfile.name, text, sizeof(userProfile.name) - 1);
    }
}

static void gender_event_cb(lv_event_t * e)
{
    uint32_t id = (uint32_t)lv_event_get_user_data(e);
    lv_obj_t * cb = lv_event_get_target_obj(e);
    bool checked = lv_obj_has_state(cb, LV_STATE_CHECKED);

    if(id==C_MALE){
        // If male checkbox value chagned
        if(checked){
            lv_obj_set_disabled(femaleCheck, true);
            
            // MALE code is 1
            userProfile.gender = 1;
        } else {
            lv_obj_set_disabled(femaleCheck, false);
        }
    } else if(id==C_FEMALE){
        if(checked){
            lv_obj_set_disabled(maleCheck, true);
            
            // FEMALE code is 2
            userProfile.gender = 2;
        } else {
            lv_obj_set_disabled(maleCheck, false);
        }
    }
    
}


static void slider_event_cb(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target_obj(e);
    int32_t value = lv_slider_get_value(slider);
    userProfile.difficulty = value;
}


static void edit_name_cb(lv_event_t *e){

     uint32_t id = (uint32_t)lv_event_get_user_data(e);

     if(id==1){
        // Show Keyboard button to add name of user
        lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN); // show
        lv_obj_clear_flag(my_textarea,LV_OBJ_FLAG_HIDDEN);
     }

}

static void my_keyboard_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_CANCEL || code == LV_EVENT_READY) {
        lv_obj_set_hidden(kb, true);
        lv_obj_set_hidden(my_textarea, true);  
    } 
}

void create_settings_screen(){
   static lv_style_t styleC_framed;
   static bool initedS = false;
   getUserProfile(userProfile);

   // Load the Language File after reading the user Profile Now
   char *filename;

   if(userProfile.language == HI) {
    // English Language Selected
    filename = HI_LANGUAGE_FILE;
   } else if(userProfile.language == DE){
    // German Language Selected
    filename = DE_LANGUAGE_FILE;
   } else {
    // English Language Selected
    filename = EN_LANGUAGE_FILE;
   }

   static JsonDocument languageFile;
   bool ready = loadLanguageFile(filename, languageFile);

    userAgeVariable = userProfile.age;
   if(!initedS) {
        lv_style_init(&styleC_framed);
        lv_style_set_radius(&styleC_framed, 10);
        lv_style_set_bg_opa(&styleC_framed, LV_OPA_80);
        lv_style_set_bg_color(&styleC_framed, lv_color_hex(0xffffff));
        initedS = true;
    }

    settings_screen = lv_obj_create(NULL);

    // Label to name the screen
    lv_obj_t *settingLabel = lv_label_create(settings_screen);
        lv_obj_set_style_text_font(settingLabel, LV_FONT_DEFAULT_MONTSERRAT_20, LV_PART_MAIN);
        lv_obj_align(settingLabel,LV_ALIGN_TOP_MID,0,7);
        lv_label_set_text_fmt(settingLabel, LV_SYMBOL_SETTINGS " %s",languageFile["setting"].as<String>());
    
    // lv_obj_t *underLine = lv_line_create(settings_screen);
    // static lv_point_precise_t line_points[] = {{25,30}, {300,30}};
    // lv_line_set_points(underLine, line_points, 2);

    ///////////// USer Settings Container //////////////////////////////////////
    lv_obj_t * userSettings_C = lv_obj_create(settings_screen);
    lv_obj_set_size(userSettings_C, 280, 200);
    lv_obj_set_scrollbar_mode(userSettings_C, LV_SCROLLBAR_MODE_OFF);
    lv_obj_align(userSettings_C, LV_ALIGN_CENTER, 0, 15);
    lv_obj_add_style(userSettings_C, &styleC_framed, 0);

     // Label to name the screen
    lv_obj_t *nameLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(nameLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(nameLabel,LV_ALIGN_LEFT_MID,0,labelY);
        lv_label_set_text_fmt(nameLabel, "%s: ",languageFile["name"].as<String>());
    
    userLabel = lv_label_create(userSettings_C);
        lv_obj_align(userLabel,LV_ALIGN_CENTER,0,labelY);
        lv_label_set_text_fmt(userLabel, "%s", userProfile.name);

    lv_obj_t *bName = lv_button_create(userSettings_C);
    lv_obj_set_size(bName, 15, 15);
    lv_obj_align(bName, LV_ALIGN_CENTER,45,labelY);
    lv_obj_t * nameBLabel = lv_label_create(bName);
    lv_obj_set_style_text_font(nameBLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(nameBLabel, LV_SYMBOL_EDIT " ");
    lv_obj_align(nameBLabel,LV_ALIGN_CENTER,0,0);
    lv_obj_add_event_cb(bName,edit_name_cb,LV_EVENT_CLICKED,(void*)1);
    
    
    
     // Label to name the screen
    lv_obj_t *ageLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(ageLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(ageLabel,LV_ALIGN_LEFT_MID,0,(labelY+25));
        lv_label_set_text_fmt(ageLabel, "%s: ",languageFile["age"].as<String>());


    // minus Age Button
    lv_obj_t *bAgeMinus = lv_button_create(userSettings_C);
    lv_obj_set_size(bAgeMinus, 15, 15);
    lv_obj_align(bAgeMinus, LV_ALIGN_CENTER,-15,(labelY+25));
    lv_obj_add_event_cb(bAgeMinus, event_cb, LV_EVENT_CLICKED, (void*)B_MINUS);
    lv_obj_t * ageMinusBLabel = lv_label_create(bAgeMinus);
    lv_obj_set_style_text_font(ageMinusBLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(ageMinusBLabel, LV_SYMBOL_MINUS " ");
    lv_obj_align(ageMinusBLabel,LV_ALIGN_CENTER,0,0);

    userAgeLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(userAgeLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(userAgeLabel,LV_ALIGN_CENTER,5,(labelY+25));
        lv_label_set_text_fmt(userAgeLabel, "%d",userAgeVariable);

    lv_obj_t *bAgePlus = lv_button_create(userSettings_C);
    lv_obj_set_size(bAgePlus, 15, 15);
    lv_obj_align(bAgePlus, LV_ALIGN_CENTER,30,(labelY+25));
    lv_obj_t * agePlusBLabel = lv_label_create(bAgePlus);
    lv_obj_set_style_text_font(agePlusBLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
    lv_label_set_text(agePlusBLabel, LV_SYMBOL_PLUS " ");
    lv_obj_align(agePlusBLabel,LV_ALIGN_CENTER,0,0);
    lv_obj_add_event_cb(bAgePlus, event_cb, LV_EVENT_CLICKED, (void*)B_PLUS);
    

     // Label to name the screen
    lv_obj_t *genderLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(genderLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(genderLabel,LV_ALIGN_LEFT_MID,0,(labelY+50));
        lv_label_set_text_fmt(genderLabel, "%s: ",languageFile["gender"].as<String>());
    
     femaleCheck = lv_checkbox_create(userSettings_C);
     lv_obj_set_style_text_font(femaleCheck, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
     const char* femaleText = languageFile["female"].as<const char*>();
    lv_checkbox_set_text(femaleCheck, femaleText);

    lv_obj_add_event_cb(femaleCheck, gender_event_cb, LV_EVENT_VALUE_CHANGED, (void*)C_FEMALE);
    lv_obj_align(femaleCheck,LV_ALIGN_CENTER,10,(labelY+50));

    maleCheck = lv_checkbox_create(userSettings_C);
    lv_obj_set_style_text_font(maleCheck, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
    const char* maleText = languageFile["male"].as<const char*>();
    lv_checkbox_set_text(maleCheck, maleText);
    lv_obj_add_event_cb(maleCheck, gender_event_cb, LV_EVENT_VALUE_CHANGED, (void*)C_MALE);
    lv_obj_align(maleCheck,LV_ALIGN_RIGHT_MID,-10,(labelY+50));

    if(userProfile.gender==MALE){
        // Male gender 
        lv_obj_set_checked(maleCheck, true);
        lv_obj_set_disabled(femaleCheck, true);
    } else {
        lv_obj_set_checked(femaleCheck, true);
        lv_obj_set_disabled(maleCheck, true);
    }

     // Label to name the screen
    lv_obj_t *languageLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(languageLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(languageLabel,LV_ALIGN_LEFT_MID,0,(labelY+75));
        lv_label_set_text_fmt(languageLabel, "%s: ",languageFile["language"].as<String>());

    lv_obj_t * languageDD = lv_dropdown_create(userSettings_C);
    lv_obj_set_size(languageDD, 130, 20);
    lv_obj_set_style_text_font(languageDD, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
    lv_obj_align(languageDD,LV_ALIGN_CENTER,40,(labelY+75));
    lv_dropdown_set_options(languageDD, "English\nGerman\nHindi");
    lv_obj_add_event_cb(languageDD, dropdown_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_dropdown_set_selected(languageDD, userProfile.language);
    // Force the dropdown to refresh its display
    lv_obj_invalidate(languageDD);
    
    // Label to name the screen
    lv_obj_t *difficultyLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(difficultyLabel, LV_FONT_DEFAULT_MONTSERRAT_12, LV_PART_MAIN);
        lv_obj_align(difficultyLabel,LV_ALIGN_LEFT_MID,0,(labelY + 100));
        lv_label_set_text_fmt(difficultyLabel, "%s: ",languageFile["difficulty"].as<String>());
    
    lv_obj_t * difficultySlider = lv_slider_create(userSettings_C);
    lv_obj_set_size(difficultySlider, 140, 20);
    lv_slider_set_range(difficultySlider,30,100);
    lv_slider_set_value(difficultySlider,userProfile.difficulty, LV_ANIM_OFF);
    lv_obj_set_style_text_font(difficultySlider, LV_FONT_DEFAULT_MONTSERRAT_8, LV_PART_MAIN);
    lv_obj_align(difficultySlider,LV_ALIGN_CENTER,60,(labelY + 100));
    lv_obj_add_event_cb(difficultySlider, slider_event_cb, LV_EVENT_RELEASED, NULL);

    lv_obj_t *normaldifficultyLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(normaldifficultyLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
        lv_obj_align(normaldifficultyLabel,LV_ALIGN_CENTER,0,(labelY + 120));
        lv_label_set_text_fmt(normaldifficultyLabel, "%s",languageFile["normal"].as<String>());

    lv_obj_t *mildifficultyLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(mildifficultyLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
        lv_obj_align(mildifficultyLabel,LV_ALIGN_CENTER,60,(labelY + 120));
        lv_label_set_text_fmt(mildifficultyLabel, "%s",languageFile["mild"].as<String>());

    lv_obj_t *hardifficultyLabel = lv_label_create(userSettings_C);
        lv_obj_set_style_text_font(hardifficultyLabel, LV_FONT_DEFAULT_MONTSERRAT_10, LV_PART_MAIN);
        lv_obj_align(hardifficultyLabel,LV_ALIGN_RIGHT_MID,0,(labelY + 120));
        lv_label_set_text_fmt(hardifficultyLabel, "%s",languageFile["hard"].as<String>());

    ///////////////////////////////////////////////////////////////////////////////

    lv_obj_t *bSave = lv_button_create(settings_screen);
    lv_obj_set_size(bSave, 80, 30);
    lv_obj_set_style_bg_color(bSave, lv_color_hex(0x00ff00), 0);
    lv_obj_align(bSave, LV_ALIGN_BOTTOM_MID,-45,-10);
    saveLabel = lv_label_create(bSave);
    lv_label_set_text_fmt(saveLabel, "%s",languageFile["save"].as<String>());
    lv_obj_add_event_cb(bSave, button_event_cb, LV_EVENT_CLICKED, (void*)1);
    lv_obj_align(saveLabel,LV_ALIGN_CENTER,0,0);

    
    lv_obj_t *bCancel = lv_button_create(settings_screen);
    lv_obj_set_size(bCancel, 80, 30);
    lv_obj_set_style_bg_color(bCancel, lv_color_hex(0x000000), 0);
    lv_obj_align(bCancel, LV_ALIGN_BOTTOM_MID,45,-10);
    lv_obj_t * cancelLabel = lv_label_create(bCancel);
    lv_label_set_text_fmt(cancelLabel, "%s",languageFile["back"].as<String>());
    lv_obj_align(cancelLabel,LV_ALIGN_CENTER,0,0);
    lv_obj_add_event_cb(bCancel, button_event_cb, LV_EVENT_CLICKED, (void*)2);

    my_textarea = lv_textarea_create(settings_screen);
    
    lv_obj_set_size(my_textarea, 280, 40);
    lv_obj_align(my_textarea, LV_ALIGN_TOP_MID, 0, 40);
     lv_obj_add_event_cb(
        my_textarea,
        textarea_event_cb,
        LV_EVENT_VALUE_CHANGED,
        NULL
    );

    kb = lv_keyboard_create(settings_screen);
    lv_obj_add_event_cb(kb, my_keyboard_cb, LV_EVENT_READY, NULL); 
    lv_obj_add_event_cb(kb, my_keyboard_cb, LV_EVENT_CANCEL, NULL); 
    
    lv_obj_set_size(kb, LV_HOR_RES, LV_VER_RES / 2);
    lv_keyboard_set_mode(kb, LV_KEYBOARD_MODE_USER_1);
    lv_keyboard_set_textarea(kb, my_textarea);

    lv_obj_set_hidden(my_textarea, true); 
    lv_obj_set_hidden(kb, true);  // hide by default
    
}