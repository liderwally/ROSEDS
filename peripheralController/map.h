#include "HardwareSerial.h"
// Includes
#include <SD.h>
#include <SPI.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>


// Structures
struct Point {
  double x;  // longitude
  double y;  // latitude
};

struct Rectangle {
  Point A, B, D;
};

Point lastCar = { 0.0000, 0.0000};
// Constants


// Utility: Haversine distance (meters)






// Function: Write configuration from JSON to DB
void writeConfigToDB(sqlite3* db, config_t* userConfig) {
  char* key;
  char* value;
  char sql[256];

  // uint8_t contrast;
  sprintf(key, "contrast");
  sprintf(value, "%d", userConfig->contrast);

  sprintf(sql, "REPLACE INTO config (item, content) VALUES ('%s', '%s');", key, value);
  char* errMsg = nullptr;
  if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
    Serial.printf("[SQLite] Insert failed: %s on item %s\n", errMsg, key);
    sqlite3_free(errMsg);
  }

  //bool showdatetime;
  sprintf(key, "showdatetime");
  sprintf(value, "%s", (userConfig->showdatetime) ? "true" : "false");
  sprintf(sql, "REPLACE INTO config (item, content) VALUES ('%s', '%s');", key, value);

  if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
    Serial.printf("[SQLite] Insert failed: %s on item %s\n", errMsg, key);
    sqlite3_free(errMsg);
  }


  //  bool sound;
  sprintf(key, "sound");
  sprintf(value, "%s", (userConfig->sound) ? "true" : "false");
  sprintf(sql, "REPLACE INTO config (item, content) VALUES ('%s', '%s');", key, value);

  if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
    Serial.printf("[SQLite] Insert failed: %s on item %s\n", errMsg, key);
    sqlite3_free(errMsg);
  }

  //  bool vibration;
  sprintf(key, "vibration");
  sprintf(value, "%s", (userConfig->vibration) ? "true" : "false");
  sprintf(sql, "REPLACE INTO config (item, content) VALUES ('%s', '%s');", key, value);

  if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
    Serial.printf("[SQLite] Insert failed: %s on item %s\n", errMsg, key);
    sqlite3_free(errMsg);
  }

  //int unit;
  sprintf(key, "unit");
  sprintf(value, "%d", userConfig->unit);
  sprintf(sql, "REPLACE INTO config (item, content) VALUES ('%s', '%s');", key, value);

  if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
    Serial.printf("[SQLite] Insert failed: %s on item %s\n", errMsg, key);
    sqlite3_free(errMsg);
  }
}

// Function: Read configuration from DB and serialize to JSON
config_t readConfigFromDB(sqlite3* db) {

  config_t userConfig;
  char sql[128];
  char key[10];

  //contrast
  sprintf(key, "contrast");
  sprintf(sql, "SELECT content FROM config WHERE item='%s';", key);
  sqlite3_stmt* stmt;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      const char* value = (const char*)sqlite3_column_text(stmt, 0);
      userConfig.contrast = atoi(value);
    }
    sqlite3_finalize(stmt);
  }

  // bool showdatetime;
  sprintf(key, "showdatetime");
  sprintf(sql, "SELECT content FROM config WHERE item='%s';", key);

  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      const char* value = (const char*)sqlite3_column_text(stmt, 0);
      userConfig.showdatetime = (strcmp(value, "true") != 0) ? true : false;
    }
    sqlite3_finalize(stmt);
  }
  // bool sound;
  sprintf(key, "contrast");
  sprintf(sql, "SELECT content FROM config WHERE item='%s';", key);
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      const char* value = (const char*)sqlite3_column_text(stmt, 0);
      userConfig.sound = (strcmp(value, "true") != 0) ? true : false;
    }
    sqlite3_finalize(stmt);
  }
  // bool vibration;
  sprintf(key, "vibration");
  sprintf(sql, "SELECT content FROM config WHERE item='%s';", key);

  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      const char* value = (const char*)sqlite3_column_text(stmt, 0);
      userConfig.vibration = (strcmp(value, "true") != 0) ? true : false;
    }
    sqlite3_finalize(stmt);
  }
  // uint8_t unit;
  sprintf(key, "unit");
  sprintf(sql, "SELECT content FROM config WHERE item='%s';", key);

  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      const char* value = (const char*)sqlite3_column_text(stmt, 0);
      userConfig.unit = (strcmp(value, "true") != 0) ? true : false;
    }
    sqlite3_finalize(stmt);
  }
  return userConfig;
}


String getSetting( const char* key) {
  String value = "";
  sqlite3_stmt* stmt;
  const char* sql = "SELECT content FROM settings WHERE item=? LIMIT 1;";

  if (sqlite3_prepare_v2(roadSignDb, sql, -1, &stmt, NULL) == SQLITE_OK) {
    sqlite3_bind_text(stmt, 1, key, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      value = (const char*)sqlite3_column_text(stmt, 0);
    }
    sqlite3_finalize(stmt);
  }
  return value;
}

void updateConfigFromDB() {
  userConfig.contrast = getSetting("contrast").toInt();
  userConfig.showdatetime = getSetting("showdatetime") == "true";
  userConfig.sound = getSetting("sound") == "true";
  userConfig.vibration = getSetting("vibration") == "true";
  userConfig.unit = getSetting("unit").toInt();
}


void setSetting(const char* key, const String& value) {
  sqlite3_stmt* stmt;
  const char* sql = "REPLACE INTO settings (item, content) VALUES (?, ?);";

  if (sqlite3_prepare_v2(roadSignDb, sql, -1, &stmt, NULL) == SQLITE_OK) {
    sqlite3_bind_text(stmt, 1, key, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, value.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) == SQLITE_DONE) {
      configUpdated = true;
    }
    sqlite3_finalize(stmt);
  }
}





// Utility: Check if point is in rectangle
bool is_point_in_rectangle(Point A, Point B, Point D, Point E) {
  double ABx = B.x - A.x, ABy = B.y - A.y;
  double ADx = D.x - A.x, ADy = D.y - A.y;
  double AEx = E.x - A.x, AEy = E.y - A.y;

  double dotAB = AEx * ABx + AEy * ABy;
  double dotAD = AEx * ADx + AEy * ADy;
  double lenAB2 = ABx * ABx + ABy * ABy;
  double lenAD2 = ADx * ADx + ADy * ADy;

  return (0 <= dotAB && dotAB <= lenAB2) && (0 <= dotAD && dotAD <= lenAD2);
}
// Utility: Get heading angle between two points (deg)
double heading_deg(Point A, Point B) {
  double dy = B.y - A.y;
  double dx = B.x - A.x;
  double angle = atan2(dy, dx) * 180.0 / PI;
  return fmod((angle + 360.0), 360.0);
}

// Main function to determine sign relevance
void checkSignsNearCar(double carLat, double carLon, double carCourse) {
  Point car = { carLon, carLat };
  if(lastCar.x == car.x && lastCar.y == car.y ){
    return;
  }
  // 1. Query active segment from SQLite (assumes only one active segment)
  const char* segQuery = "SELECT id, ax, ay, bx, by, dx, dy FROM route_segments WHERE 1=1;";
  sqlite3_stmt* stmt;
  if (sqlite3_prepare_v2(roadSignDb, segQuery, -1, &stmt, NULL) == SQLITE_OK) {
    if (sqlite3_step(stmt) == SQLITE_ROW) {
      int seg_id = sqlite3_column_int(stmt, 0);
      Rectangle r = {
        { sqlite3_column_double(stmt, 1), sqlite3_column_double(stmt, 2) },
        { sqlite3_column_double(stmt, 3), sqlite3_column_double(stmt, 4) },
        { sqlite3_column_double(stmt, 5), sqlite3_column_double(stmt, 6) }
      };
      sqlite3_finalize(stmt);

      if (is_point_in_rectangle(r.A, r.B, r.D, car)) {
        double heading = heading_deg(r.A, r.B);
        if (fabs(heading - carCourse) <= 20) {
          // 2. Fetch road signs from this segment
          char signQuery[128];
          sprintf(signQuery, "SELECT id, name, latitude, longitude, course_min, course_max, message, location FROM road_signs WHERE route_id=%d", seg_id);

          if (sqlite3_prepare_v2(roadSignDb, signQuery, -1, &stmt, NULL) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
              int signid = sqlite3_column_int(stmt, 0);
              const char* signname = (const char*)sqlite3_column_text(stmt, 1);
              double slat = sqlite3_column_double(stmt, 2);
              double slon = sqlite3_column_double(stmt, 3);
              double cmin = sqlite3_column_double(stmt, 4);
              double cmax = sqlite3_column_double(stmt, 5);
              const char* signmsg = (const char*)sqlite3_column_text(stmt, 6);
              const char* signloc = (const char*)sqlite3_column_text(stmt, 7);


              double dist = haversine(carLat, carLon, slat, slon);
              if (dist < 100 && carCourse >= cmin && carCourse <= cmax) {
                Serial.print("Relevant sign: ");
                Serial.println(signname);
                Serial.print("Distance: ");
                Serial.println(dist);
                // Check for duplicates by ID
                if (curr_roadsign.signid != signid) {
                  last_roadsign = curr_roadsign;

                  curr_roadsign.signid = signid;
                  strncpy(curr_roadsign.signname, signname, sizeof(curr_roadsign.signname));
                  strncpy(curr_roadsign.signmessage, signmsg, sizeof(curr_roadsign.signmessage));
                  strncpy(curr_roadsign.signlocation, signloc, sizeof(curr_roadsign.signlocation));
                  curr_roadsign.loclat = slat;
                  curr_roadsign.loclong = slon;
                  status["newSign"] = true;

                  Serial.print("Relevant sign: ");
                  Serial.println(signmsg);
                  Serial.print("Distance: ");
                  Serial.println(dist);
                }
              }
            }
            sqlite3_finalize(stmt);
          }
        }
      }else{
        Serial.printf("\nThe point %f , %f is not in any route.....\n",(float)car.x, (float)car.y);
      }
    } else {
      sqlite3_finalize(stmt);
    }
  } else {
    Serial.println("[SQLite] Failed to prepare segment query.");
  }

  lastCar = car;
}
