
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>


#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
#define MAX_IMG_SIZE 44700


// struct config_t {
//   uint8_t contrast;
//   bool showdatetime;
//   bool sound;
//   bool vibration;
//   uint8_t unit;
// };

#define DEG_TO_RAD  0.017453292519943295

#ifdef __cplusplus
extern "C" {
#endif

// // enum declarations

extern  double haversine(double lat1, double lon1, double lat2, double lon2);
// Native global variables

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

extern uint8_t get_var_gsm_signal();
extern void set_var_gsm_signal(uint8_t value);



void floatToString(char * dest , float value);
void longToString(char * dest , long value);
void intToString(char * dest, int value );




#ifdef __cplusplus
}
#endif
