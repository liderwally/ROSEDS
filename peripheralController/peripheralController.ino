//primary includes
#include <stdio.h>
#include <stdlib.h>
#include <SD.h>
#include <SPI.h>
#include <WiFi.h>
#include <ArduinoJson.h>
// #include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
// #include <GSMSimSMS.h>
#include <sqlite3.h>
#include <SPIFFS.h>

//basic includes
#include "defines.h"
#include "vars.h"

struct roadsign_t {
  int signid;
  char signname[64];
  char signmessage[128];
  char signlocation[128];
  float loclat;
  float loclong;
};

struct config_t {
  uint8_t contrast;
  bool showdatetime;
  bool sound;
  bool vibration;
  uint8_t unit;
};

roadsign_t curr_roadsign;
roadsign_t last_roadsign;
unsigned long lastSignTime = 0;
const unsigned long SIGN_INTERVAL = 10000;  // milliseconds
int currentSignIndex = 0;
const int TOTAL_SIGNS = 10;


roadsign_t simulatedSigns[10] = {
  { 1, "Stop Sign", "Stop Sign Ahead", "/signpics/spaced_8.bin",         -6.763876, 39.203401 },
  { 2, "Speed Limit 50", "Speed Limit 50km/h", "/signpics/spaced_50.bin", -6.763795, 39.204951 },
  { 3, "Yield", "Yield to traffic", "/signpics/spaced_18.bin",              -6.763887, 39.204767 },
  { 4, "No Parking", "No Parking Zone", "/signpics/spaced_66.bin",      -6.763163, 39.204369 },
  { 5, "Pedestrian Crossing", "Pedestrian Crossing Ahead", "/signpics/spaced_15.bin", -6.763807, 39.203078 },
  { 6, "Children at Play", "Children Zone", "/signpics/spaced_16.bin",   -6.762296, 39.203964 },
  { 7, "Railroad Crossing", "Railroad Crossing Ahead", "/signpics/spaced_58.bin", -6.763241, 39.203592 },
  { 8, "School Zone", "School Zone - Slow Down", "/signpics/spaced_4.bin",-6.763538, 39.204837 },
  { 9, "Slippery Road", "Caution: Slippery When Wet", "/signpics/spaced_39.bin", -6.763387, 39.203839 },
  {10, "Roundabout Ahead", "Roundabout Coming Up", "/signpics/spaced_44.bin", -6.762918, 39.204380 }
};






sqlite3* roadSignDb;
config_t userConfig;  // <- global configuration object
bool configUpdated = false;


//server object at port 80
AsyncWebServer server(80);

// global documents
/* 
*Status will tell the slave device which data is ready 
* It will contain the following 
* 1. position stata (if there is new location, speed , or course)
* 2. Sign Image (if there is an updated image)
* 2. new megpsage/notification
* 3. gsm signal quality changes 
 */
JsonDocument status;
JsonDocument data;



//gps variables
constexpr int IUTBITRATE = 9600;
// constexpr SoftwareSerialConfig swSerialConfig = SWSERIAL_8E1;
constexpr uint32_t hwSerialConfig = SERIAL_8N1;
constexpr int BLOCKSIZE = 16;  // use fractions of 256

//gps object
TinyGPSPlus gps;
//serial objects
// EspSoftwareSerial::UART gsmSerial;
// SoftwareSerial gpsSerial(GPS_RX_PIN,GPS_TX_PIN);
HardwareSerial& gpsSerial(Serial2);
// GSMSimSMS gsm(gsmSerial);


String ret_stmnt;

//secondary includes
#include "filesman.h"

#include "sqldb.h"
#include "map.h"

//define this header file after including and instantiate everything
#include "helper.h"  // contains all other functions that are reqired by the system
// for communication
#include "com.h"




void setup() {
  Serial.begin(115200);
  Serial.println("Booting...");
  delay(3000);

  data["message"] = String("Slow down!");
  data["curr_sign"] = String("Stop");
  data["curr_sign_loc"] = String("/signpics/spaced_15.bin");
  // data["curr_sign_car_distance"] = 150;
  // data["lat"] = (float)-6.8;
  // data["lon"] = (float)39.2;
  // data["datetime"] = String("2025-05-21T12:00:00");
  // data["speed"] = 102;

  status["newSign"] = false;
  status["newPosition"] = true;
  status["newMessage"] = false;
  status["newsignal"] = false;


  //intiate gps module
  Serial.println("Starting the gps communication...");
  // gsmSerial.begin(IUTBITRATE, swSerialConfig, GSM_RX_PIN, GSM_TX_PIN, false);
  gpsSerial.begin(IUTBITRATE, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN, false);
  gpsSerial.setRxBufferSize(2 * BLOCKSIZE);
  // gsm_setup();
  // initiating a file system
  Serial.println("Starting the file manager ");
  SD_Setup();

  //initialize sql database
  sqlite3_initialize();
  initDatabase();
  updateConfigFromDB();

  //initiaitng a http server
  Serial.println("Starting the http server...");
  server_setup();

  // For testing only — force simulate
  strncpy(curr_roadsign.signname, "Stop Sign", sizeof(curr_roadsign.signname));
  strncpy(curr_roadsign.signmessage, "Stop your vehicle", sizeof(curr_roadsign.signmessage));
  strncpy(curr_roadsign.signlocation, "/signpics/spaced_15.bin", sizeof(curr_roadsign.signlocation));
  curr_roadsign.signid = 1;
  status["newSign"] = true;
}

void loop() {
  tick_gps();
  int lat1 = (int)gps.location.lat();
  int lat2 = (int)get_var_latitude();
  bool ver = lat1 == lat2;
  if (ver || gps.course.isUpdated()) {
    status["newPosition"] = true;
    checkSignsNearCar(gps.location.lat(), gps.location.lng(), gps.course.deg());
  }



  unsigned long now = millis();

  if (now - lastSignTime >= SIGN_INTERVAL) {
    lastSignTime = now;

    // Simulated coordinates and heading
    // double simulatedLat = -6.7520;
    // double simulatedLon = 39.2360;
    double simulatedCourse = 90.0;  // heading East

    // Set current simulated sign into the database
    const roadsign_t  sign = simulatedSigns[currentSignIndex];

    char sql[512];
    snprintf(sql, sizeof(sql),
             "DELETE FROM road_signs; "
             "INSERT INTO road_signs (id, route_id, latitude, longitude, course_min, course_max, message, image_path) "
             "VALUES (%d, 1, %f, %f, %f, %f, '%s', '%s');",
             sign.signid, sign.loclat,sign.loclong, simulatedCourse - 10, simulatedCourse + 10,
             sign.signmessage, sign.signlocation);

    char* errMsg;
    if (sqlite3_exec(roadSignDb, sql, NULL, NULL, &errMsg) != SQLITE_OK) {
      Serial.printf("Error updating simulated sign: %s\n", errMsg);
      sqlite3_free(errMsg);
    }

    // Call the sign checker with simulated GPS
    checkSignsNearCar(sign.loclat,sign.loclong, simulatedCourse);
    // For testing only — force simulate
    curr_roadsign = sign;
    // strncpy(curr_roadsign.signname, sign.name, sizeof(sign.name));
    // strncpy(curr_roadsign.signmessage, sign.message, sizeof(sign.message));
    // strncpy(curr_roadsign.signlocation, sign.image_path, sizeof(sign.image_path));
    // curr_roadsign.signid = sign.id;
    status["newSign"] = true;

    Serial.printf("[Sim] Triggered sign %d: %s\n", sign.signid, sign.signmessage);

    // Rotate to next sign
    currentSignIndex = (currentSignIndex + 1) % TOTAL_SIGNS;
  }
}
