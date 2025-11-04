#include "vars.h"
#include <string.h>
#include <stdio.h>


int32_t contrast = 5;
bool vibration_enable = true;
int32_t length_unit = 0;
bool datetime_vissible = 1;
char current_msg[100] = { 0 };
int32_t current_speed = 1;
char curr_speed_unit_str[100] = { 0 };
char curr_sign_text[100] = { 0 };
char datetime_str[100] = { 0 };
char curr_length_unit_str[3] = "";
char signloc_str[100] = { 0 };
float latitude = 0.000;
float sign_car_distance = 100;
float longitude = 0.00;
bool signs_visible = true;
bool sound_enable = true;
char lengthUnitsStr[4][3] = { "Km ", "m  ", "ml ", "yd " };
char speedUnitsStr[4][4] = { "Kph ", "mps ", "mph ", "yph " };
bool fsready = false;
bool requireConfigUpdate = false;
bool newContrast = true;
bool bootStatus = false;


bool is_booting_done() {
  return bootStatus;
}
void set_boot_status(bool value) {
  bootStatus = value;
}

bool is_there_new_contrast() {
  return newContrast;
}
void updates_on_contrast(bool value) {
  newContrast = value;
}

bool is_there_new_configuration() {
  return requireConfigUpdate;
}
void updates_on_configuration(bool value) {
  requireConfigUpdate = value;
}

int32_t get_var_contrast() {
  return contrast;
}
void set_var_contrast(int32_t value) {
  contrast = value;
}
int32_t get_var_length_unit() {
  return length_unit;
}
void set_var_length_unit(int32_t value) {
  length_unit = value;
  set_var_curr_length_unit_str(lengthUnitsStr[value]);  //set the reference
  set_var_curr_speed_unit_str(speedUnitsStr[value]);    //same
}
bool get_var_datetime_vissible() {
  return datetime_vissible;
}
void set_var_datetime_vissible(bool value) {
  datetime_vissible = value;
}
const char *get_var_current_msg() {
  return current_msg;
}
void set_var_current_msg(const char *value) {
  strncpy(current_msg, value, sizeof(current_msg) / sizeof(char));
  current_msg[sizeof(current_msg) / sizeof(char) - 1] = 0;
}
int32_t get_var_current_speed() {
  return current_speed;
}
void set_var_current_speed(int32_t value) {
  current_speed = value;
}
const char *get_var_curr_speed_unit_str() {
  return curr_speed_unit_str;
}
void set_var_curr_speed_unit_str(const char *value) {
  strncpy(curr_speed_unit_str, value, 4);
  curr_speed_unit_str[3] = 0;
}
const char *get_var_curr_sign_text() {
  return curr_sign_text;
}
void set_var_curr_sign_text(const char *value) {
  strncpy(curr_sign_text, value, sizeof(curr_sign_text) / sizeof(char));
  curr_sign_text[sizeof(curr_sign_text) / sizeof(char) - 1] = 0;
}
const char *get_var_curr_length_unit_str() {
  return curr_length_unit_str;
}
void set_var_curr_length_unit_str(const char *value) {
  strncpy(curr_length_unit_str, value, 4);
  curr_length_unit_str[3] = 0;
}
const char *get_var_datetime_str() {
  return datetime_str;
}
void set_var_datetime_str(const char *value) {
  strncpy(datetime_str, value, sizeof(datetime_str) / sizeof(char));
  datetime_str[sizeof(datetime_str) / sizeof(char) - 1] = 0;
}
float get_var_latitude() {
  return latitude;
}
void set_var_latitude(float value) {
  latitude = value;
}
float get_var_longitude() {
  return longitude;
}
void set_var_longitude(float value) {
  longitude = value;
}
float get_var_sign_car_distance() {
  return sign_car_distance;
}
void set_var_sign_car_distance(float value) {
  sign_car_distance = value;
}
bool get_var_signs_visible() {
  return signs_visible;
}
void set_var_signs_visible(bool value) {
  signs_visible = value;
}
bool get_var_sound_enable() {
  return sound_enable;
}
void set_var_sound_enable(bool value) {
  sound_enable = value;
}
bool get_var_vibration_enable() {
  return vibration_enable;
}
void set_var_vibration_enable(bool value) {
  vibration_enable = value;
}
bool get_filesystem_status() {
  return fsready;
}
void set_filesystem_status(bool status) {
  fsready = status;
}
const char *get_var_curr_sign_loc_str() {
  return signloc_str;
}
void set_var_curr_sign_loc_str(const char *value) {
  strncpy(signloc_str, value, sizeof(signloc_str) / sizeof(char));
  signloc_str[sizeof(signloc_str) / sizeof(char) - 1] = 0;
}


void floatToString(char *dest, float value) {
  sprintf(dest, "%f", value);
}
void longToString(char *dest, long value) {
  sprintf(dest, "%ld", value);
}
void intToString(char *dest, int value) {
  sprintf(dest, "%d", value);
}