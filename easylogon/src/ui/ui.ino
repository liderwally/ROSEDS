#include <lvgl.h>
#include <TFT_eSPI.h>
#include <../lv_conf.h>
#include "screens.h"
#include "ui.h"
#include "vars.h"
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
// #define IMG_SIZE 44700

// uint8_t * sign_img_array =(uint8_t *)malloc(IMG_SIZE * sizeof(uint8_t));


// const lv_image_dsc_t img_spaved = {
//   .header.magic = LV_IMAGE_HEADER_MAGIC,
//   .header.cf = LV_COLOR_FORMAT_RGB565,
//   .header.flags = 0,
//   .header.w = 149,
//   .header.h = 150,
//   .header.stride = 298,
//   .data_size = IMG_SIZE,
//   .data = sign_img_array,
// };


//touch scree definitions

#include <XPT2046_Touchscreen.h>
#define CONTRAST_PIN 22
// Defines the T_CS Touchscreen PIN.
#define T_CS_PIN 13  //--> T_CS
XPT2046_Touchscreen touchscreen(T_CS_PIN);
//________________________________________________________________________________ touchscreen_read()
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
// void log_print(lv_log_level_t level, const char * buf) {
//   LV_UNUSED(level);
//   Serial.println(buf);
//   Serial.flush();
// }
//________________________________________________________________________________


// Defines the PIN for the LED.
// DELETE OR COMMENT OUT THE LINES OF CODE BELOW IF YOU DON'T WANT TO USE LEDS.
#define LED_PIN 27

// Defines the width and height of the screen.
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320

// Variables for x, y and z values ​​on the touchscreen.
int x, y, z;
uint32_t oldLengthUnit = 0; 

#define DRAW_BUF_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];


void setup() {
  Serial.begin(115200);
  Serial.println();


  Serial.println("ESP32 + TFT LCD Touchscreen ILI9341 320x240 + LVGL");
  Serial.println();

  String LVGL_Arduino = String("LVGL Library Version: ") + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();
  Serial.println(LVGL_Arduino);

  // Start LVGL.
  Serial.printf("Starting lvgl! \n");
  lv_init();
  // Register print function for debugging.
  // lv_log_register_print_cb(log_print);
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
  Serial.printf("reached here! \n");
  // set_var_curr_speed_unit_str("mps");

}


void loop() {

  ui_tick();
  lv_task_handler();  // let the GUI do its work.
  lv_tick_inc(10);     // tell LVGL how much time has passed.
  delay(10);           // let this time pass.
}



