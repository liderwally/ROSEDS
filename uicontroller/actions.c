#include "actions.h"
#include "ui.h"
#include "vars.h"

// currentScreen = screenId - 1;
// lv_obj_t *screen = getLvglObjectFromIndex(currentScreen);
// lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);


void action_goto_main_page(lv_event_t *e) {
  //get the main setting screen
  lv_obj_t *screen = getLvglObjectFromIndex(1);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_settings_page(lv_event_t *e) {
  //get the main setting screen
  lv_obj_t *screen = getLvglObjectFromIndex(2);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_tools_page(lv_event_t *e) {
  //get the main setting screen
  lv_obj_t *screen = getLvglObjectFromIndex(3);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_messages_page(lv_event_t *e) {
  //get the messages screen
  lv_obj_t *screen = getLvglObjectFromIndex(4);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}

void action_goto_history_page(lv_event_t *e) {
  //get the main setting screen
  lv_obj_t *screen = getLvglObjectFromIndex(5);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}
void action_goto_lists_page(lv_event_t *e) {
  //get the main setting screen
  lv_obj_t *screen = getLvglObjectFromIndex(6);
  lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
}


void action_save_settings(lv_event_t *e) {
  updates_on_configuration(true);
}

void action_show_warning_sign(lv_event_t *e, bool state) {
  set_var_signs_visible(state);
}

void action_set_sound(lv_event_t *e, bool state) {
  set_var_sound_enable(state);
}

void action_set_vibrations(lv_event_t *e, bool state) {
  set_var_vibration_enable(state);
}

void action_show_date_time(lv_event_t *e, bool state) {
  if (state) {
    lv_obj_clear_flag(objects.datetimelabel, LV_OBJ_FLAG_HIDDEN);
  } else {
    lv_obj_add_flag(objects.datetimelabel, LV_OBJ_FLAG_HIDDEN);
  }
}

void action_refresh_contrast(lv_event_t *e) {
  lv_obj_t *obj = lv_event_get_target_obj(e);
  uint32_t value = lv_roller_get_selected(obj);
  set_var_contrast(value);
  updates_on_contrast(true);
}
