#include "actions.h"



// currentScreen = screenId - 1;
// lv_obj_t *screen = getLvglObjectFromIndex(currentScreen);
// lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);

void action_goto_main_page(lv_event_t * e){
    //get the main setting screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(0);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_settings_page(lv_event_t * e){
    //get the main setting screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(1);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_tools_page(lv_event_t * e){
    //get the main setting screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(2);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_messages_page(lv_event_t * e){
    //get the messages screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(3);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_history_page(lv_event_t * e){
    //get the main setting screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(4);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}
void action_goto_lists_page(lv_event_t * e){
    //get the main setting screen
    (void *)e;
    lv_obj_t *screen = getLvglObjectFromIndex(5);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}


void action_save_settings(lv_event_t * e){

}

void action_show_warning_sign(lv_event_t * e){

}
void action_set_sound(lv_event_t * e){

}
void action_set_vibrations(lv_event_t * e){

}
void action_show_date_time(lv_event_t * e){

}
void action_refresh_contrast(lv_event_t * e){

}
void action_refresh_unit(lv_event_t * e){

}