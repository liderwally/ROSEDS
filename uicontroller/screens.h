#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H
#define ARDUINO_LOOP_STACK_SIZE 40960


#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

  typedef struct _objects_t {
    lv_obj_t *logo;
    lv_obj_t *main;
    lv_obj_t *settings;
    lv_obj_t *tools;
    lv_obj_t *messages;
    lv_obj_t *history;
    lv_obj_t *lists;
    lv_obj_t *logo_spinner;
    lv_obj_t *logotxt1;
    lv_obj_t *logotxt2;
    lv_obj_t *boottxt;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *home_main_container;
    lv_obj_t *top_bar;
    lv_obj_t *middle_bar;
    lv_obj_t *sign_image;
    lv_obj_t *sign_details_label;
    lv_obj_t *bottom_bar;
    lv_obj_t *obj5;
    lv_obj_t *sign_car_dist_indicator;
    lv_obj_t *speed_indicator_container;
    lv_obj_t *obj6;
    lv_obj_t *menu_main_container;
    lv_obj_t *options_container;
    lv_obj_t *option_settings;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *option_settings_1;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *option_settings_3;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *option_settings_4;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *option_settings_2;
    lv_obj_t *obj15;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *datetimelabel;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *obj22;  //signcardistance value
    lv_obj_t *obj23;  //signcardistance unit
    lv_obj_t *obj24;  //speed value
    lv_obj_t *obj25;  //speed unit
    lv_obj_t *settings_main_container;
    lv_obj_t *settings_navbar;
    lv_obj_t *obj26;
    lv_obj_t *obj27;
    lv_obj_t *settings_items_container;
    lv_obj_t *setting_item_1;
    lv_obj_t *setting_item_2;
    lv_obj_t *setting_item_3;
    lv_obj_t *setting_item_4;
    lv_obj_t *setting_item_5;
    lv_obj_t *setting_item_6;
    lv_obj_t *obj28;  // units roller
    lv_obj_t *obj29;
    lv_obj_t *tools_main_container;
    lv_obj_t *tools_navbar;
    lv_obj_t *obj30;
    lv_obj_t *obj31;
    lv_obj_t *msg_container;
    lv_obj_t *msg_label;
    lv_obj_t *settings_items_container_1;
    lv_obj_t *messages_main_container;
    lv_obj_t *messages_navbar;
    lv_obj_t *obj32;
    lv_obj_t *obj33;
    lv_obj_t *settings_items_container_2;
    lv_obj_t *history_main_container;
    lv_obj_t *history_navbar;
    lv_obj_t *obj34;
    lv_obj_t *obj35;
    lv_obj_t *settings_items_container_3;
    lv_obj_t *lists_main_container;
    lv_obj_t *lists_navbar;
    lv_obj_t *obj36;
    lv_obj_t *obj37;
    lv_obj_t *settings_items_container_4;
  } objects_t;

  extern objects_t objects;


  enum ScreensEnum {
    SCREEN_ID_LOGO = 1,
    SCREEN_ID_MAIN = 2,
    SCREEN_ID_SETTINGS = 3,
    SCREEN_ID_TOOLS = 4,
    SCREEN_ID_MESSAGES = 5,
    SCREEN_ID_HISTORY = 6,
    SCREEN_ID_LISTS = 7,
  };



  void create_screen_main();
  void tick_screen_main();

  void create_screen_settings();
  void tick_screen_settings();

  void create_screen_tools();
  void tick_screen_tools();

  void create_screen_messages();
  void tick_screen_messages();

  void create_screen_history();
  void tick_screen_history();

  void create_screen_lists();
  void tick_screen_lists();

  void tick_screen_by_id(enum ScreensEnum screenId);
  void tick_screen(int screen_index);

  void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/