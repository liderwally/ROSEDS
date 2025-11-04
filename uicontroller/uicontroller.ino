// extern bool requireConfigUpdate = false;
// extern bool newContrast = true;


#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <../lv_conf.h>
#include <stdlib.h>
#include <stdio.h>
#include "tunes.h"


#define IMG_W 150
#define IMG_H 150
// #define IMG_SIZE 45000


lv_img_dsc_t sign_img;
static uint8_t sign_buf[45000];


//variables used globally
#include "filesyshelper.h"

//touch screen definitions
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
#define USR_CONTRAST_PIN 25
#define CONTRAST_PIN 22  //touchscreen pin
// Defines the T_CS Touchscreen PIN.
#define T_CS_PIN 13  //--> Touchscreen select pin
// Defines the PIN for the LED.
// DELETE OR COMMENT OUT THE LINES OF CODE BELOW IF YOU DON'T WANT TO USE LEDS.
#define LED_PIN 27
//lvgl draw buffer size
#define DRAW_BUF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 10 * (LV_COLOR_DEPTH / 8))
// Defines the width and height of the screen.
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320




uint32_t draw_buf[DRAW_BUF_SIZE / 4];
bool newdatarecvd = false;
bool newimagerecvd = false;


// Variables for x, y and z values ​​on the touchscreen.
int x;
int y;
int z;

uint32_t oldLengthUnit = 0;
int counter_one_sec = 0;
bool counted_one_sec = false;
lv_timer_t* one_sec_timer;
uint32_t bootLimiter = 0;
uint8_t bootCounter = 0;
uint32_t loopdelay = 0;
bool hasReloaded = false;

struct Config {
  uint8_t contrast;
  bool showdatetime;
  bool sound;
  bool vibration;
  uint8_t unit;
} config;


#include "helper.h"
#include "screens.h"
#include "vars.h"
#include "actions.h"
#include "ui.h"
#include "com.h"











#include <XPT2046_Touchscreen.h>

XPT2046_Touchscreen touchscreen(T_CS_PIN);
// Get the Touchscreen data.
void touchscreen_read(lv_indev_t* indev, lv_indev_data_t* data) {
  // Checks if Touchscreen was touched, and prints X, Y and Pressure (Z)
  if (touchscreen.touched()) {
    // Get Touchscreen points
    TS_Point p = touchscreen.getPoint();
    touchscreen.setRotation(2);
    // Calibrate Touchscreen points with map function to the correct width and height.
    int32_t x = map(p.x, 150, 3940, 1, SCREEN_WIDTH);
    int32_t y = map(p.y, 216, 3840, 1, SCREEN_HEIGHT);
    int32_t z = p.z;

    data->state = LV_INDEV_STATE_PRESSED;

    // Set the coordinates.
    data->point.x = x;
    data->point.y = y;

    // Print Touchscreen info about X, Y and Pressure (Z) on the Serial Monitor.
    Serial.print("X = ");
    Serial.print(x);
    Serial.print(" | Y = ");
    Serial.print(y);
    Serial.print(" | Pressure = ");
    Serial.print(z);
    Serial.println();
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}
//________________________________________________________________________________
// If logging is enabled, it will inform the user about what is happening in the library.
void log_print(lv_log_level_t level, const char* buf) {
  LV_UNUSED(level);
  Serial.println(buf);
  Serial.flush();
}
//________________________________________________________________________________

TaskHandle_t uiJobHandle;
TaskHandle_t comJobHandle;

void setup() {
  Serial.begin(115200);
  Serial.println();
  set_boot_status(false);
  bootLimiter = millis();
  //startin the file system
  bool fsready = SPIFFS.begin(true);
  while (!fsready) {
    Serial.println("SPIFFS failed to mount");
    ESP.restart();
    return;
  }
  set_filesystem_status(fsready);
  memset(sign_buf, 0x00, IMG_W * IMG_H * 2);
  com_setup();
  Serial.println("ESP32 + TFT LCD Touchscreen ILI9341 320x240 + LVGL");
  Serial.println();

  String LVGL_Arduino = String("LVGL Library Version: ") + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();
  Serial.println(LVGL_Arduino);

  sign_img.header.magic = LV_IMAGE_HEADER_MAGIC;
  sign_img.header.cf = LV_COLOR_FORMAT_RGB565;
  sign_img.header.flags = 0;
  // sign_img.header.always_zero = 0,
  sign_img.header.w = IMG_W;
  sign_img.header.h = IMG_H;
  sign_img.header.stride = IMG_W * 2;
  sign_img.data_size = IMG_W * IMG_H * 2;
  sign_img.data = (const uint8_t*)sign_buf;

  // Start LVGL.
  Serial.printf("Starting lvgl! \n");
  lv_init();


  // Register print function for debugging.
  lv_log_register_print_cb(log_print);
  Serial.printf("Starting touchscreen! \n");
  // Start the SPI for the touchscreen and init the touchscreen.
  touchscreen.begin();


  // Set the Touchscreen rotation in landscape mode.
  // Note: in some displays, the touchscreen might be upside down, so you might need to set the rotation to 2. "touchscreen.setRotation(2);"
  touchscreen.setRotation(0);

  Serial.printf("creating display object! \n");
  // Create a display object.
  lv_display_t* disp;

  // Initialize the TFT display using the TFT_eSPI library.
  disp = lv_tft_espi_create(SCREEN_WIDTH, SCREEN_HEIGHT, draw_buf, sizeof(draw_buf));
  lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_0);

  // disp->screen_cnt();
  // Initialize an LVGL input device object (Touchscreen).
  lv_indev_t* indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  
  // Set the callback function to read Touchscreen input.
  lv_indev_set_read_cb(indev, touchscreen_read);
  Serial.printf("Starting ui! \n");
  ui_init();

  contrast_setup();
  contrast_set(7);
  Serial.printf("reached here! \n");

  File imgfile = SPIFFS.open("/curr_sign.bin", "r");
  String validity = SPIFFS.exists("/curr_sign.bin") ? " " : " do not ";
  Serial.printf("\nThe file : %s %s exists in the filesystem\n", "/curr_sign.bin", validity.c_str());


  one_sec_timer = lv_timer_create([](lv_timer_t* timer) {
    counter_one_sec++;
    counted_one_sec = true;
  },
                                  1000, NULL);


  getConfigurationFromServer();
  set_var_length_unit(config.unit);
  set_var_curr_sign_text("LET'S START YOUR ENGINE!\0");
  set_var_current_msg("Welcome again. Remember to check your car before driving!...\0");
  set_var_current_speed(102);
  set_var_sign_car_distance(10.0);
  set_var_curr_length_unit_str("m\0");
  set_var_curr_speed_unit_str("mph\0");
}


void loop() {
  miseloop();
  {
    if (hasReloaded) {
      Serial.println(".");
      getStatus();
      if (status["newSign"].as<bool>() || status["newPosition"].as<bool>() || status["newMessage"].as<bool>() || status["newsignal"].as<bool>()) {
        bool sccss = getdata();


        newdatarecvd = false;
        if (sccss) {
          if (status["newMessage"].as<bool>()) {
            playToneByType(NOTIFICATION);
          }
          newdatarecvd = true;
        }
        if (status["newSign"].as<bool>()) {
          update_sign_image();
          playToneByType(ALERT);
          status["newSign"] = false;
        }
        status["newPosition"] = false;
        status["newMessage"] = false;
        status["newsignal"] = false;
      }
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
  }
}


void miseloop() {
  Serial.println();
  {
    if (counted_one_sec) {  //this will be valid after each second

      if (!is_booting_done() && !hasReloaded) {
        bootCounter++;
      }
      counted_one_sec = false;
    }
  }
  {
    if (bootCounter > 6) {
      hasReloaded = true;
    }
  }
  {
    if (hasReloaded) {
      // playToneByType(SUCCESS);
      set_boot_status(true);
    }
  }
  {
    if (is_there_new_configuration()) {
      sendConfigToServer();
      playToneByType(SUCCESS);
      updates_on_configuration(false);
    }
  }
  {
    if (is_there_new_contrast()) {
      contrast_set(get_var_contrast());
      updates_on_contrast(false);
    }
  }

  if (newdatarecvd && is_booting_done()) {

    // String signmsg = data["message"].as<String>();
    // set_var_current_msg(signmsg.c_str());

    // String signtxt = data["curr_sign"].as<String>();
    // set_var_curr_sign_text(signtxt.c_str());

    // data["curr_sign_loc"].as<String>();

    char txt[100];

    if (data["message"] != "") {
      memset(txt, 0, 100);
      String signmsg = data["message"].as<String>();
      int strsize = signmsg.length();
      strncpy(txt, signmsg.c_str(), strsize);
      txt[strsize] = '\0';
      Serial.println("text set now contain");
      Serial.println(txt);
      set_var_current_msg(txt);
    }

    if (data["curr_sign"] != "") {
      memset(txt, 0, 100);
      String signtxt = data["curr_sign"].as<String>();
      int strsize = signtxt.length();
      strncpy(txt, signtxt.c_str(), strsize);
      txt[strsize] = '\0';
      Serial.println("text now set contain");
      Serial.println(txt);
      set_var_curr_sign_text(txt);
    }

    // if (data["curr_sign_loc"] != "") {
    //   memset(txt, 0, 100);
    //   String signpath = data["curr_sign_loc"].as<String>();
    //   int strsize = signpath.length();
    //   strncpy(txt, signpath.c_str(), strsize);
    //   txt[strsize] = '\0';
    //   Serial.println("text set now contain");
    //   Serial.println(txt);
    //   // set_var_curr_sign_loc_str(txt);
    // }

    if (data["datetime"] != "") {
      memset(txt, 0, 100);
      String datestr = data["datetime"].as<String>();
      int strsize = datestr.length();
      strncpy(txt, datestr.c_str(), strsize);
      txt[strsize] = '\0';
      Serial.println("text set now contain");
      Serial.println(txt);
      set_var_datetime_str(txt);
    }

    set_var_sign_car_distance(data["curr_sign_car_distance"].as<int>());

    set_var_latitude(data["lat"].as<float>());

    set_var_longitude(data["lon"].as<float>());

    // String datetimestr = data["datetime"].as<String>();

    // set_var_datetime_str(datetimestr.c_str());

    set_var_current_speed(data["speed"].as<int>());
    newdatarecvd = false;
  }


  ui_tick();
  lv_task_handler();  // let the GUI do its work.

  loopdelay = millis() - loopdelay;
  if (loopdelay < 1) {
    loopdelay += 1;
    vTaskDelay(1 / portTICK_PERIOD_MS);  // wait for one second
  }
  lv_tick_inc(loopdelay);  // Increment tick every 1 millisecond
  loopdelay = millis();
}


// void ui_tick_job(void* pvParameters) {
//   (void)pvParameters;
//   for (;;) {
//     miseloop();
//   }
// }