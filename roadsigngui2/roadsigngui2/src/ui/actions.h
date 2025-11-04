#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_goto_settings_page(lv_event_t * e);
extern void action_goto_messages_page(lv_event_t * e);
extern void action_goto_tools_page(lv_event_t * e);
extern void action_goto_history_page(lv_event_t * e);
extern void action_goto_lists_page(lv_event_t * e);
extern void action_save_settings(lv_event_t * e);
extern void action_goto_main_page(lv_event_t * e);
extern void action_show_warning_sign(lv_event_t * e);
extern void action_set_sound(lv_event_t * e);
extern void action_set_vibrations(lv_event_t * e);
extern void action_show_date_time(lv_event_t * e);
extern void action_refresh_contrast(lv_event_t * e);
extern void action_refresh_unit(lv_event_t * e);


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/