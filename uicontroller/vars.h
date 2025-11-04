
#include <stdint.h>
#include <stdbool.h>
#include <string.h>



// extern bool requireConfigUpdate = false;
// extern bool newContrast = true;

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations



// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_CONTRAST = 0,
    FLOW_GLOBAL_VARIABLE_LENGTH_UNIT = 1,
    FLOW_GLOBAL_VARIABLE_DATETIME_VISSIBLE = 2,
    FLOW_GLOBAL_VARIABLE_VIBRATION_ENABLE = 3,
    FLOW_GLOBAL_VARIABLE_SOUND_ENABLE = 4,
    FLOW_GLOBAL_VARIABLE_SIGNS_VISIBLE = 5,
    FLOW_GLOBAL_VARIABLE_CURRENT_MSG = 6,
    FLOW_GLOBAL_VARIABLE_CURRENT_SPEED = 7,
    FLOW_GLOBAL_VARIABLE_CURR_SPEED_UNIT_STR = 8,
    FLOW_GLOBAL_VARIABLE_CURR_SIGN_TEXT = 9,
    FLOW_GLOBAL_VARIABLE_CURR_LENGTH_UNIT_STR = 10,
    FLOW_GLOBAL_VARIABLE_DATETIME_STR = 11
};

// Native global variables

extern bool is_booting_done();
extern void set_boot_status(bool value);
extern bool is_there_new_contrast();
extern void updates_on_contrast(bool value);
extern bool is_there_new_configuration();
extern void updates_on_configuration(bool value);
extern float get_var_latitude();
extern void set_var_latitude(float value);
extern float get_var_longitude();
extern void set_var_longitude(float value);
extern float get_var_sign_car_distance();
extern void set_var_sign_car_distance(float value);
extern int32_t get_var_contrast();
extern void set_var_contrast(int32_t value);
extern int32_t get_var_length_unit();
extern void set_var_length_unit(int32_t value);
extern bool get_var_datetime_vissible();
extern void set_var_datetime_vissible(bool value);
extern bool get_var_vibration_enable();
extern void set_var_vibration_enable(bool value);
extern bool get_var_sound_enable();
extern void set_var_sound_enable(bool value);
extern bool get_var_signs_visible();
extern void set_var_signs_visible(bool value);
extern const char *get_var_current_msg();
extern void set_var_current_msg(const char *value);
extern int32_t get_var_current_speed();
extern void set_var_current_speed(int32_t value);
extern const char *get_var_curr_speed_unit_str();
extern void set_var_curr_speed_unit_str(const char *value);
extern const char *get_var_curr_sign_text();
extern void set_var_curr_sign_text(const char *value);
extern const char *get_var_curr_length_unit_str();
extern void set_var_curr_length_unit_str(const char *value);
extern const char *get_var_datetime_str();
extern void set_var_datetime_str(const char *value);
extern const char *get_var_curr_sign_loc_str();
extern void set_var_curr_sign_loc_str(const char *value);
extern bool get_filesystem_status();
extern void set_filesystem_status(bool status);





void floatToString(char * dest , float value);
void longToString(char * dest , long value);
void intToString(char * dest, int value );




#ifdef __cplusplus
}
#endif