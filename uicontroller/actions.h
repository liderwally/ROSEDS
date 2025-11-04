#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>




#ifdef __cplusplus
extern "C" {
#endif

// extern {
//   // lv_img_set_src(objects.sign_image, "S:/curr_sign.bin");  // S: = SPIFFS; A: = SD card
//   // lv_obj_align(objects.sign_image, LV_ALIGN_CENTER, 0, 0);
//   lv_img_set_src(obj, &sign_img );
// }
extern void action_goto_settings_page(lv_event_t * e);
extern void action_goto_messages_page(lv_event_t * e);
extern void action_goto_tools_page(lv_event_t * e);
extern void action_goto_history_page(lv_event_t * e);
extern void action_goto_lists_page(lv_event_t * e);
extern void action_save_settings(lv_event_t * e);
extern void action_goto_main_page(lv_event_t * e);
extern void action_show_warning_sign(lv_event_t * e, bool state);
extern void action_set_sound(lv_event_t * e, bool state);
extern void action_set_vibrations(lv_event_t * e, bool state);
extern void action_show_date_time(lv_event_t * e, bool state);
extern void action_refresh_contrast(lv_event_t * e);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/