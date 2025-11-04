#include "vars.h"
#include <string.h>



int32_t contrast;
bool vibration_enable;
int32_t length_unit;
bool datetime_vissible;
char current_msg[100] = { 0 };
int32_t current_speed;
char curr_speed_unit_str[100] = { 0 };
char curr_sign_text[100] = { 0 };
char datetime_str[100] = { 0 };
int32_t length_unit;
char curr_length_unit_str[3] = { 0 };
float latitude;
float sign_car_distance;
float longitude;
bool signs_visible;
bool sound_enable;




int32_t get_var_contrast() {return contrast;}
void set_var_contrast(int32_t value) {contrast = value;}
int32_t get_var_length_unit() {return length_unit;}
void set_var_length_unit(int32_t value) {length_unit = value;}
bool get_var_datetime_vissible() {return datetime_vissible;}
void set_var_datetime_vissible(bool value) {datetime_vissible = value;}
const char *get_var_current_msg() {return current_msg;}
void set_var_current_msg(const char *value) {
    strncpy(current_msg, value, sizeof(current_msg) / sizeof(char));
    current_msg[sizeof(current_msg) / sizeof(char) - 1] = 0;
}
int32_t get_var_current_speed() {return current_speed;}
void set_var_current_speed(int32_t value) {current_speed = value;}
const char *get_var_curr_speed_unit_str() {return curr_speed_unit_str;}
void set_var_curr_speed_unit_str(const char *value) {
    strncpy(curr_speed_unit_str, value, sizeof(curr_speed_unit_str) / sizeof(char));
    curr_speed_unit_str[sizeof(curr_speed_unit_str) / sizeof(char) - 1] = 0;
}
const char *get_var_curr_sign_text() {return curr_sign_text;}
void set_var_curr_sign_text(const char *value) {
    strncpy(curr_sign_text, value, sizeof(curr_sign_text) / sizeof(char));
    curr_sign_text[sizeof(curr_sign_text) / sizeof(char) - 1] = 0;
}
const char *get_var_curr_length_unit_str() {return curr_length_unit_str;}
void set_var_curr_length_unit_str(const char *value) {
    strncpy(curr_length_unit_str, value, sizeof(curr_length_unit_str) / sizeof(char));
    curr_length_unit_str[sizeof(curr_length_unit_str) / sizeof(char) - 1] = 0;
}
const char *get_var_datetime_str() {
    return datetime_str;
}
void set_var_datetime_str(const char *value) {
    strncpy(datetime_str, value, sizeof(datetime_str) / sizeof(char));
    datetime_str[sizeof(datetime_str) / sizeof(char) - 1] = 0;
}
float get_var_latitude() {return latitude;}
void set_var_latitude(float value) {latitude = value;}
int32_t get_var_length_unit() {return length_unit;}
void set_var_length_unit(int32_t value) {length_unit = value;}
float get_var_longitude() {return longitude;}
void set_var_longitude(float value) {longitude = value;}
float get_var_sign_car_distance() {return sign_car_distance;}
void set_var_sign_car_distance(float value) {sign_car_distance = value;}
bool get_var_signs_visible() {return signs_visible;}
void set_var_signs_visible(bool value) {signs_visible = value;}
bool get_var_sound_enable() {return sound_enable;}
void set_var_sound_enable(bool value) {sound_enable = value;}
bool get_var_vibration_enable() {return vibration_enable;}
void set_var_vibration_enable(bool value) {vibration_enable = value;}