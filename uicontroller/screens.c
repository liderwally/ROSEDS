#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"
#include <stdio.h>
#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;



static void event_handler_cb_main_obj5(lv_event_t *e) {
  lv_event_code_t event = lv_event_get_code(e);
  if (event == LV_EVENT_VALUE_CHANGED) {
    lv_obj_t *ta = lv_event_get_target(e);
    if (tick_value_change_obj != ta) {
      const char *value = get_var_current_msg();
      lv_textarea_set_text(ta, value);
    }
  }
}

static void event_handler_checked_cb_settings_obj0(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_show_warning_sign(e, true);
  }
}

static void event_handler_unchecked_cb_settings_obj0(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (!lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_show_warning_sign(e, false);
  }
}

static void event_handler_checked_cb_settings_obj1(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_set_sound(e, true);
  }
}

static void event_handler_unchecked_cb_settings_obj1(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (!lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_set_sound(e, false);
  }
}

static void event_handler_checked_cb_settings_obj2(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_set_vibrations(e, true);
  }
}

static void event_handler_unchecked_cb_settings_obj2(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (!lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_set_vibrations(e, false);
  }
}

static void event_handler_checked_cb_settings_obj3(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_show_date_time(e, true);
  }
}

static void event_handler_unchecked_cb_settings_obj3(lv_event_t *e) {
  lv_obj_t *ta = lv_event_get_target(e);
  if (!lv_obj_has_state(ta, LV_STATE_CHECKED)) {
    action_show_date_time(e, false);
  }
}

static void event_handler_cb_settings_obj28(lv_event_t *e) {
  lv_event_code_t event = lv_event_get_code(e);
  if (event == LV_EVENT_VALUE_CHANGED) {
    lv_obj_t *ta = lv_event_get_target(e);
    if (tick_value_change_obj != ta) {
      int32_t value = lv_roller_get_selected(ta);
      set_var_length_unit(value);
    }
  }
}




void create_screen_logo() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.logo = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  lv_obj_set_style_bg_color(obj, lv_color_hex(0xff103c41), LV_PART_MAIN | LV_STATE_DEFAULT);
  {
    lv_obj_t *parent_obj = obj;
    {
      lv_obj_t *obj = lv_spinner_create(parent_obj);
      lv_spinner_set_anim_params(obj, 1000, 60);
      objects.logo_spinner = obj;
      lv_obj_set_pos(obj, 87, 198);
      lv_obj_set_size(obj, 54, 53);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff3f2020), LV_PART_INDICATOR | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
      lv_obj_set_style_arc_width(obj, 8, LV_PART_INDICATOR | LV_STATE_DEFAULT);
      lv_obj_set_style_arc_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    }
    {
      lv_obj_t *obj = lv_label_create(parent_obj);
      objects.logotxt1 = obj;
      lv_obj_set_pos(obj, 19, 33);
      lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
      lv_obj_set_style_text_font(obj, &lv_font_montserrat_22, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_width(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_left(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_color(obj, lv_color_hex(0xff050000), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_opa(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_spread(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM | LV_BORDER_SIDE_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_label_set_text(obj, "ROADSIGN MAPPING");
    }
    {
      lv_obj_t *obj = lv_label_create(parent_obj);
      objects.logotxt2 = obj;
      lv_obj_set_pos(obj, 17, 92);
      lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
      lv_obj_set_style_text_font(obj, &lv_font_montserrat_22, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff8c7373), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(obj, lv_color_hex(0xff0c0000), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_left(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_width(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_spread(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_shadow_opa(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM | LV_BORDER_SIDE_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_label_set_text(obj, "& DETECTION SYSTEM");
    }
    {
      lv_obj_t *obj = lv_label_create(parent_obj);
      objects.boottxt = obj;
      lv_obj_set_pos(obj, 80, 269);
      lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
      lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_label_set_text(obj, "Booting...");
    }
  }

  tick_screen_logo();
}


void tick_screen_logo() {
  printf("\n\rTrying to tick the logo screen\n");
  if (is_booting_done()) {
    printf("\n\rBooting done loading main screen\n");
    loadScreen(SCREEN_ID_MAIN);
  }
}


void create_screen_main() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.main = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      lv_obj_t *obj = lv_tabview_create(parent_obj);
      lv_tabview_set_tab_bar_size(obj, 22);
      lv_tabview_set_tab_bar_position(obj, LV_DIR_BOTTOM);

      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      printf("Screens home tabview \n");
      {
        lv_obj_t *parent_obj = obj;
        {
          lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "home");
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              // home_main_container
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.home_main_container = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 240, 298);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  // top_bar
                  lv_obj_t *obj = lv_obj_create(parent_obj);
                  objects.top_bar = obj;
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, 240, 48);
                  lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                  {
                    lv_obj_t *parent_obj = obj;
                    {
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      lv_obj_set_pos(obj, 4, 27);
                      lv_obj_set_size(obj, 235, 20);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          objects.datetimelabel = obj;
                          lv_obj_set_pos(obj, 46, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_text(obj, get_var_datetime_str());
                        }
                      }
                    }
                    {
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      lv_obj_set_pos(obj, 0, 2);
                      lv_obj_set_size(obj, 101, 20);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_text(obj, "LAT:");
                        }
                        {
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          objects.obj20 = obj;
                          lv_obj_set_pos(obj, 36, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                          lv_label_set_text(obj, "0.000\0");
                        }
                      }
                    }
                    {
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      lv_obj_set_pos(obj, 117, 0);
                      lv_obj_set_size(obj, 101, 20);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_text(obj, "LON:\0");
                        }
                        {
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          objects.obj21 = obj;
                          lv_obj_set_pos(obj, 36, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                          lv_label_set_text(obj, "0.000\0");
                        }
                      }
                    }
                  }
                }
                {
                  // middle_bar
                  lv_obj_t *obj = lv_obj_create(parent_obj);
                  objects.middle_bar = obj;
                  lv_obj_set_pos(obj, 5, 45);
                  lv_obj_set_size(obj, 230, 176);
                  lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_bottom(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_top(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                  {
                    lv_obj_t *parent_obj = obj;
                    {
                      // sign_image
                      lv_obj_t *obj = lv_img_create(parent_obj);
                      objects.sign_image = obj;
                      lv_obj_set_pos(obj, 45, 0);
                      lv_obj_set_size(obj, 150, 150);
                      lv_img_set_src(obj, &img_spaved);  // lv_img_set_src(obj, &sign_img );
                    }
                    {
                      lv_obj_t *obj = lv_label_create(parent_obj);
                      objects.sign_details_label = obj;
                      lv_obj_set_pos(obj, 106, 160);
                      lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                      lv_obj_set_style_text_color(obj, lv_color_hex(0xff212121), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_label_set_text(obj, "STOP\0");
                    }
                  }
                }
                {
                  // bottom_bar
                  lv_obj_t *obj = lv_obj_create(parent_obj);
                  objects.bottom_bar = obj;
                  lv_obj_set_pos(obj, 5, 221);
                  lv_obj_set_size(obj, 230, 77);
                  lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_radius(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_opa(obj, 20, LV_PART_MAIN | LV_STATE_DEFAULT);
                  {
                    lv_obj_t *parent_obj = obj;
                    {
                      // msg_container
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.msg_container = obj;
                      lv_obj_set_pos(obj, -1, 54);
                      lv_obj_set_size(obj, 230, 20);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          // msg_label
                          lv_obj_t *obj = lv_label_create(parent_obj);
                          objects.msg_label = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                          lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                          lv_label_set_text(obj, "Let the adventure begin");
                        }
                      }
                    }
                    {
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      lv_obj_set_pos(obj, 0, 0);
                      lv_obj_set_size(obj, 230, 54);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_TEXTAREA_PLACEHOLDER | LV_STATE_DEFAULT);
                      lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          // sign_car_dist_indicator
                          lv_obj_t *obj = lv_obj_create(parent_obj);
                          objects.sign_car_dist_indicator = obj;
                          lv_obj_set_pos(obj, 3, 2);
                          lv_obj_set_size(obj, 115, 50);
                          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_START, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_END, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj22 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_34, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "00\0");
                            }
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj23 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "m\0");
                            }
                          }
                        }
                        {
                          // speed_indicator_container
                          lv_obj_t *obj = lv_obj_create(parent_obj);
                          objects.speed_indicator_container = obj;
                          lv_obj_set_pos(obj, 132, 2);
                          lv_obj_set_size(obj, 105, 50);
                          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_END, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_START, LV_PART_MAIN | LV_STATE_DEFAULT);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj24 = obj;
                              lv_obj_set_pos(obj, 12, 6);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_34, LV_PART_MAIN | LV_STATE_DEFAULT);

                              lv_label_set_text(obj, "00");
                            }
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj25 = obj;
                              lv_obj_set_pos(obj, 65, 29);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_label_set_text(obj, "mps\0");
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        {
          lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Menu");
          objects.logotxt2 = obj;
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              // menu_main_container
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.menu_main_container = obj;
              lv_obj_set_pos(obj, 0, 2);
              lv_obj_set_size(obj, 240, 296);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  // options_container
                  lv_obj_t *obj = lv_obj_create(parent_obj);
                  objects.options_container = obj;
                  lv_obj_set_pos(obj, 0, 43);
                  lv_obj_set_size(obj, 240, 253);
                  lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_opa(obj, 40, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_text_opa(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                  {
                    lv_obj_t *parent_obj = obj;
                    {
                      // option_settings
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.option_settings = obj;
                      lv_obj_set_pos(obj, 11, 3);
                      lv_obj_set_size(obj, 220, 30);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_PRESSED);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_PRESSED);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_btn_create(parent_obj);
                          objects.obj7 = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, 220, 30);
                          lv_obj_add_event_cb(obj, action_goto_settings_page, LV_EVENT_PRESSED, (void *)0);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_opa(obj, 170, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj8 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "Settings\0");
                            }
                          }
                        }
                      }
                    }
                    {
                      // option_settings_1
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.option_settings_1 = obj;
                      lv_obj_set_pos(obj, 11, 38);
                      lv_obj_set_size(obj, 220, 30);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_btn_create(parent_obj);
                          objects.obj9 = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, 220, 30);
                          lv_obj_add_event_cb(obj, action_goto_messages_page, LV_EVENT_PRESSED, (void *)0);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_opa(obj, 170, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj10 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "Messages\0");
                            }
                          }
                        }
                      }
                    }
                    {
                      // option_settings_3
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.option_settings_3 = obj;
                      lv_obj_set_pos(obj, 11, 93);
                      lv_obj_set_size(obj, 220, 30);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_btn_create(parent_obj);
                          objects.obj11 = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, 220, 30);
                          lv_obj_add_event_cb(obj, action_goto_tools_page, LV_EVENT_PRESSED, (void *)0);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_opa(obj, 170, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj12 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "Tools\0");
                            }
                          }
                        }
                      }
                    }
                    {
                      // option_settings_4
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.option_settings_4 = obj;
                      lv_obj_set_pos(obj, 12, 139);
                      lv_obj_set_size(obj, 220, 30);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_btn_create(parent_obj);
                          objects.obj13 = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, 220, 30);
                          lv_obj_add_event_cb(obj, action_goto_history_page, LV_EVENT_PRESSED, (void *)0);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_opa(obj, 170, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj14 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "History\0");
                            }
                          }
                        }
                      }
                    }
                    {
                      // option_settings_2
                      lv_obj_t *obj = lv_obj_create(parent_obj);
                      objects.option_settings_2 = obj;
                      lv_obj_set_pos(obj, 10, 191);
                      lv_obj_set_size(obj, 220, 30);
                      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
                      {
                        lv_obj_t *parent_obj = obj;
                        {
                          lv_obj_t *obj = lv_btn_create(parent_obj);
                          objects.obj15 = obj;
                          lv_obj_set_pos(obj, 0, 0);
                          lv_obj_set_size(obj, 220, 30);
                          lv_obj_add_event_cb(obj, action_goto_lists_page, LV_EVENT_PRESSED, (void *)0);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_bg_opa(obj, 170, LV_PART_MAIN | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                          lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
                          lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_CHECKED);
                          {
                            lv_obj_t *parent_obj = obj;
                            {
                              lv_obj_t *obj = lv_label_create(parent_obj);
                              objects.obj16 = obj;
                              lv_obj_set_pos(obj, 0, 0);
                              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                              lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                              lv_label_set_text(obj, "Lists\0");
                            }
                          }
                        }
                      }
                    }
                  }
                }
                {
                  lv_obj_t *obj = lv_obj_create(parent_obj);
                  objects.obj17 = obj;
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, 240, 43);
                  lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_radius(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
                  {
                    lv_obj_t *parent_obj = obj;
                    {
                      lv_obj_t *obj = lv_label_create(parent_obj);
                      objects.obj18 = obj;
                      lv_obj_set_pos(obj, 89, 11);
                      lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                      lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                      lv_label_set_text(obj, "MENU\0");
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  tick_screen_main();
}

uint32_t oldUnitIndex = 2;

void tick_screen_main() {
  printf("\n\rTrying to tick the main screen\n");

  // 1. Update Date/Time Label
  {
    const char *new_val = get_var_datetime_str();
    const char *cur_val = lv_label_get_text(objects.datetimelabel);
    if (new_val[0] != '\0' && strcmp(new_val, cur_val) != 0) {
      lv_label_set_text(objects.datetimelabel, new_val);
    }
  }

  // 2. Update Units (Speed & Distance)
  {
    int32_t newUnitIndex = get_var_length_unit();
    if (newUnitIndex != oldUnitIndex) {
      const char *speed_unit = get_var_curr_speed_unit_str();
      const char *dist_unit = get_var_curr_length_unit_str();
      if (speed_unit[0] != '\0') lv_label_set_text(objects.obj25, speed_unit);
      if (dist_unit[0] != '\0') lv_label_set_text(objects.obj23, dist_unit);
      oldUnitIndex = newUnitIndex;
    }
  }

  // 3. Update Latitude Label
  {
    char new_val[12];
    snprintf(new_val, sizeof(new_val), "%0.4f", get_var_latitude());
    new_val[sizeof(new_val) - 1] = '\0';
    const char *cur = lv_label_get_text(objects.obj20);
    if (new_val[0] != '\0' && strcmp(cur, new_val) != 0) {
      lv_label_set_text(objects.obj20, new_val);
    }
  }

  // 4. Update Longitude Label
  {
    char new_val[12];
    snprintf(new_val, sizeof(new_val), "%0.4f", get_var_longitude());
    new_val[sizeof(new_val) - 1] = '\0';
    const char *cur = lv_label_get_text(objects.obj21);
    if (new_val[0] != '\0' && strcmp(cur, new_val) != 0) {
      lv_label_set_text(objects.obj21, new_val);
    }
  }

  // 5. Update Sign Details Label
  {
    const char *new_val = get_var_curr_sign_text();
    const char *cur_val = lv_label_get_text(objects.sign_details_label);
    if (new_val[0] != '\0' && strcmp(cur_val, new_val) != 0) {
      lv_label_set_text(objects.sign_details_label, new_val);
    }
  }

  // 6. Update Message label
  {
    char *new_val = get_var_current_msg();
    char *cur_val = lv_label_get_text(objects.msg_label);
    if (new_val[0] != '\0' && strcmp(cur_val, new_val) != 0) {
      new_val[99] = '\0';
      lv_label_set_text(objects.msg_label, new_val);
    }
  }

  // 7. Update Speed Label
  {
    char new_val[6];
    snprintf(new_val, sizeof(new_val), "%lu", get_var_current_speed());
    new_val[sizeof(new_val) - 1] = '\0';
    const char *cur = lv_label_get_text(objects.obj24);
    if (new_val[0] != '\0' && strcmp(cur, new_val) != 0) {
      lv_label_set_text(objects.obj24, new_val);
    }
  }

  // 8. Update Distance to Sign Label
  {
    char new_val[6];
    snprintf(new_val, sizeof(new_val), "%d", (int)get_var_sign_car_distance());
    new_val[sizeof(new_val) - 1] = '\0';
    const char *cur = lv_label_get_text(objects.obj22);
    if (new_val[0] != '\0' && strcmp(cur, new_val) != 0) {
      lv_label_set_text(objects.obj22, new_val);
    }
  }
}




void create_screen_settings() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.settings = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      // settings_main_container
      lv_obj_t *obj = lv_obj_create(parent_obj);
      objects.settings_main_container = obj;
      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
      {
        lv_obj_t *parent_obj = obj;
        {
          // settings_navbar
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_navbar = obj;
          lv_obj_set_pos(obj, 0, 0);
          lv_obj_set_size(obj, 240, 30);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              lv_obj_t *obj = lv_btn_create(parent_obj);
              objects.obj26 = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 62, 30);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_CLICKED, (void *)0);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_obj_add_event_cb(obj, action_save_settings, LV_EVENT_PRESSED, (void *)0);
                  lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_label_set_text(obj, "BACK\0");
                }
              }
            }
            {
              lv_obj_t *obj = lv_label_create(parent_obj);
              objects.obj27 = obj;
              lv_obj_set_pos(obj, 90, 7);
              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
              lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_label_set_text(obj, "SETTINGS\0");
            }
          }
        }
        {
          // settings_items_container
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_items_container = obj;
          lv_obj_set_pos(obj, 0, 30);
          lv_obj_set_size(obj, 240, 290);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              // setting_item_1
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_1 = obj;
              lv_obj_set_pos(obj, 0, 11);
              lv_obj_set_size(obj, 200, 33);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 4, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_checkbox_create(parent_obj);
                  objects.obj0 = obj;
                  lv_obj_set_pos(obj, 11, 3);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_checkbox_set_text(obj, "Show Warning Sign");
                  lv_obj_add_event_cb(obj, event_handler_checked_cb_settings_obj0, LV_EVENT_VALUE_CHANGED, (void *)1);
                  lv_obj_add_event_cb(obj, event_handler_unchecked_cb_settings_obj0, LV_EVENT_VALUE_CHANGED, (void *)0);
                }
              }
            }
            {
              // setting_item_2
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_2 = obj;
              lv_obj_set_pos(obj, 1, 36);
              lv_obj_set_size(obj, 200, 30);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_checkbox_create(parent_obj);
                  objects.obj1 = obj;
                  lv_obj_set_pos(obj, 11, 3);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_checkbox_set_text(obj, "Notification Sound");
                  lv_obj_add_event_cb(obj, event_handler_checked_cb_settings_obj1, LV_EVENT_VALUE_CHANGED, (void *)1);
                  lv_obj_add_event_cb(obj, event_handler_unchecked_cb_settings_obj1, LV_EVENT_VALUE_CHANGED, (void *)0);
                }
              }
            }
            {
              // setting_item_3
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_3 = obj;
              lv_obj_set_pos(obj, 1, 59);
              lv_obj_set_size(obj, 200, 30);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_checkbox_create(parent_obj);
                  objects.obj2 = obj;
                  lv_obj_set_pos(obj, 11, 3);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_checkbox_set_text(obj, "Vibrations");
                  lv_obj_add_event_cb(obj, event_handler_checked_cb_settings_obj2, LV_EVENT_VALUE_CHANGED, (void *)1);
                  lv_obj_add_event_cb(obj, event_handler_unchecked_cb_settings_obj2, LV_EVENT_VALUE_CHANGED, (void *)0);
                }
              }
            }
            {
              // setting_item_4
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_4 = obj;
              lv_obj_set_pos(obj, 1, 84);
              lv_obj_set_size(obj, 200, 30);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_checkbox_create(parent_obj);
                  objects.obj3 = obj;
                  lv_obj_set_pos(obj, 11, 3);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_checkbox_set_text(obj, "Show Date and Time");
                  lv_obj_add_event_cb(obj, event_handler_checked_cb_settings_obj3, LV_EVENT_VALUE_CHANGED, (void *)1);
                  lv_obj_add_event_cb(obj, event_handler_unchecked_cb_settings_obj3, LV_EVENT_VALUE_CHANGED, (void *)0);
                }
              }
            }
            {
              // setting_item_5
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_5 = obj;
              lv_obj_set_pos(obj, 1, 109);
              lv_obj_set_size(obj, 200, 50);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              // lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
              // lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
              // lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              // lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
              // lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 88, 9);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_label_set_text(obj, "Contrast");
                }
                {
                  // lv_obj_t *obj = lv_bar_create(parent_obj);
                  // objects.obj29 = obj;
                  // lv_obj_set_pos(obj, 44, 31);
                  // lv_obj_set_size(obj, 150, 10);
                  // lv_bar_set_range(obj, 0, 15);
                  // lv_bar_set_mode(obj, LV_BAR_MODE_RANGE);
                  // lv_bar_set_value(obj, 5, LV_ANIM_ON);
                  // lv_bar_set_start_value(obj, 5, LV_ANIM_ON);

                  lv_obj_t *obj = lv_roller_create(parent_obj);
                  objects.obj29 = obj;
                  lv_obj_set_pos(obj, 44, 31);
                  lv_obj_set_size(obj, 95, 30);
                  lv_roller_set_options(obj, "1\n2\n3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n13\n14\n15", LV_ROLLER_MODE_INFINITE);
                  // lv_obj_add_event_cb(obj, action_refresh_unit, LV_EVENT_VALUE_CHANGED, (void *)0);
                  lv_obj_add_event_cb(obj, action_refresh_contrast, LV_EVENT_VALUE_CHANGED, (void *)0);
                  // lv_obj_add_event_cb(obj, event_handler_cb_settings_obj29, LV_EVENT_ALL, 0);
                  //
                }
              }
            }
            {
              // setting_item_6
              lv_obj_t *obj = lv_obj_create(parent_obj);
              objects.setting_item_6 = obj;
              lv_obj_set_pos(obj, 1, 109);
              lv_obj_set_size(obj, 200, 50);
              lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW_WRAP, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 88, 9);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_label_set_text(obj, "Unit");
                }
                {
                  lv_obj_t *obj = lv_roller_create(parent_obj);
                  objects.obj28 = obj;
                  lv_obj_set_pos(obj, 420, -1219);
                  lv_obj_set_size(obj, 95, 29);
                  lv_roller_set_options(obj, "Kilometer\nMeter\nMiles\nYard", LV_ROLLER_MODE_INFINITE);
                  // lv_obj_add_event_cb(obj, action_refresh_unit, LV_EVENT_VALUE_CHANGED, (void *)0);
                  lv_obj_add_event_cb(obj, event_handler_cb_settings_obj28, LV_EVENT_ALL, 0);
                  lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
              }
            }
          }
        }
      }
    }
  }
  // printf("\n\r Setting Screen Done\n");
  tick_screen_settings();
}

void tick_screen_settings() {
  // printf("\n\r Trying to tick the Setting Screen\n");
  {
    int32_t new_val = get_var_contrast();
    // int32_t cur_val = lv_bar_get_value(objects.obj29);
    int32_t cur_val = lv_roller_get_selected(objects.obj29);
    if (new_val != cur_val) {
      tick_value_change_obj = objects.obj29;


      lv_roller_set_selected(objects.obj29, new_val, LV_ANIM_OFF);
      set_var_contrast(new_val);
      updates_on_contrast(true);
      // action_refresh_contrast();

      tick_value_change_obj = NULL;
    }
  }
  {
    if (!(lv_obj_get_state(objects.obj28) & LV_STATE_EDITED)) {
      int32_t new_val = get_var_length_unit();
      int32_t cur_val = lv_roller_get_selected(objects.obj28);
      if (new_val != cur_val) {
        tick_value_change_obj = objects.obj28;

        lv_roller_set_selected(objects.obj28, new_val, LV_ANIM_OFF);

        tick_value_change_obj = NULL;
      }
    }
  }
}

void create_screen_tools() {
  printf("\n\r Tools Screen Start\n");
  lv_obj_t *obj = lv_obj_create(0);
  objects.tools = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      // tools_main_container
      lv_obj_t *obj = lv_obj_create(parent_obj);
      objects.tools_main_container = obj;
      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
      {
        lv_obj_t *parent_obj = obj;
        {
          // tools_navbar
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.tools_navbar = obj;
          lv_obj_set_pos(obj, 0, 0);
          lv_obj_set_size(obj, 240, 30);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              lv_obj_t *obj = lv_btn_create(parent_obj);
              objects.obj30 = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 62, 30);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_CLICKED, (void *)0);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_PRESSING, (void *)0);
                  lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_label_set_text(obj, "BACK");
                }
              }
            }
            {
              lv_obj_t *obj = lv_label_create(parent_obj);
              objects.obj31 = obj;
              lv_obj_set_pos(obj, 90, 7);
              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
              lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_label_set_text(obj, "TOOLS");
            }
          }
        }
        {
          // settings_items_container_1
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_items_container_1 = obj;
          lv_obj_set_pos(obj, 0, 30);
          lv_obj_set_size(obj, 240, 290);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
      }
    }
  }
  printf("\n\r Tools Screen Done\n");
  tick_screen_tools();
}

void tick_screen_tools() {
  printf("\n\r Ticking the Tool Done\n");
}

void create_screen_messages() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.messages = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      // messages_main_container
      lv_obj_t *obj = lv_obj_create(parent_obj);
      objects.messages_main_container = obj;
      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
      {
        lv_obj_t *parent_obj = obj;
        {
          // messages_navbar
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.messages_navbar = obj;
          lv_obj_set_pos(obj, 0, 0);
          lv_obj_set_size(obj, 240, 30);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              lv_obj_t *obj = lv_btn_create(parent_obj);
              objects.obj32 = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 50, 30);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_CLICKED, (void *)0);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_PRESSING, (void *)0);
                  lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_label_set_text(obj, "BACK");
                }
              }
            }
            {
              lv_obj_t *obj = lv_label_create(parent_obj);
              objects.obj33 = obj;
              lv_obj_set_pos(obj, 90, 7);
              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
              lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_label_set_text(obj, "MESSAGES");
            }
          }
        }
        {
          // settings_items_container_2
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_items_container_2 = obj;
          lv_obj_set_pos(obj, 0, 30);
          lv_obj_set_size(obj, 240, 290);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
      }
    }
  }

  tick_screen_messages();
}

void tick_screen_messages() {
}

void create_screen_history() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.history = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      // history_main_container
      lv_obj_t *obj = lv_obj_create(parent_obj);
      objects.history_main_container = obj;
      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
      {
        lv_obj_t *parent_obj = obj;
        {
          // history_navbar
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.history_navbar = obj;
          lv_obj_set_pos(obj, 0, 0);
          lv_obj_set_size(obj, 240, 30);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              lv_obj_t *obj = lv_btn_create(parent_obj);
              objects.obj34 = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 50, 30);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_CLICKED, (void *)0);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_PRESSING, (void *)0);
                  lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_label_set_text(obj, "BACK");
                }
              }
            }
            {
              lv_obj_t *obj = lv_label_create(parent_obj);
              objects.obj35 = obj;
              lv_obj_set_pos(obj, 89, 7);
              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
              lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_label_set_text(obj, "HISTORY");
            }
          }
        }
        {
          // settings_items_container_3
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_items_container_3 = obj;
          lv_obj_set_pos(obj, 0, 30);
          lv_obj_set_size(obj, 240, 290);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
      }
    }
  }

  tick_screen_history();
}

void tick_screen_history() {
}

void create_screen_lists() {
  lv_obj_t *obj = lv_obj_create(0);
  objects.lists = obj;
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_set_size(obj, 240, 320);
  {
    lv_obj_t *parent_obj = obj;
    {
      // lists_main_container
      lv_obj_t *obj = lv_obj_create(parent_obj);
      objects.lists_main_container = obj;
      lv_obj_set_pos(obj, 0, 0);
      lv_obj_set_size(obj, 240, 320);
      lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
      {
        lv_obj_t *parent_obj = obj;
        {
          // lists_navbar
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.lists_navbar = obj;
          lv_obj_set_pos(obj, 0, 0);
          lv_obj_set_size(obj, 240, 30);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          {
            lv_obj_t *parent_obj = obj;
            {
              lv_obj_t *obj = lv_btn_create(parent_obj);
              objects.obj36 = obj;
              lv_obj_set_pos(obj, 0, 0);
              lv_obj_set_size(obj, 50, 30);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1a384b), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_PRESSED);
              lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_CHECKED);
              lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_CLICKED, (void *)0);
              {
                lv_obj_t *parent_obj = obj;
                {
                  lv_obj_t *obj = lv_label_create(parent_obj);
                  lv_obj_set_pos(obj, 0, 0);
                  lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                  lv_obj_add_event_cb(obj, action_goto_main_page, LV_EVENT_PRESSING, (void *)0);
                  lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                  lv_label_set_text(obj, "BACK");
                }
              }
            }
            {
              lv_obj_t *obj = lv_label_create(parent_obj);
              objects.obj37 = obj;
              lv_obj_set_pos(obj, 101, 7);
              lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
              lv_obj_set_style_text_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
              lv_label_set_text(obj, "LISTS");
            }
          }
        }
        {
          // settings_items_container_4
          lv_obj_t *obj = lv_obj_create(parent_obj);
          objects.settings_items_container_4 = obj;
          lv_obj_set_pos(obj, 0, 30);
          lv_obj_set_size(obj, 240, 290);
          lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_bg_opa(obj, 200, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_clip_corner(obj, true, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_COLUMN, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_main_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_cross_place(obj, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
          lv_obj_set_style_flex_track_place(obj, LV_FLEX_ALIGN_SPACE_EVENLY, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
      }
    }
  }

  tick_screen_lists();
}

void tick_screen_lists() {
}


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
  tick_screen_logo,
  tick_screen_main,
  tick_screen_settings,
  tick_screen_tools,
  tick_screen_messages,
  tick_screen_history,
  tick_screen_lists,
};


void tick_screen(int screen_index) {
  tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
  tick_screen_funcs[screenId - 1]();
}

void create_screens() {
  lv_disp_t *dispp = lv_disp_get_default();
  lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
  lv_disp_set_theme(dispp, theme);



  printf("Screens one by one! \n");

  create_screen_logo();
  printf("Screens logon done! \n");
  create_screen_main();
  printf("Screens main done! \n");
  create_screen_settings();
  printf("Screens settings done! \n");
  create_screen_tools();
  printf("Screens tools done! \n");
  create_screen_messages();
  printf("Screens messages done! \n");
  create_screen_history();
  printf("Screens history done! \n");
  create_screen_lists();
  printf("Screens lists done! \n");
  printf("Done all screens one by one! \n");
}
