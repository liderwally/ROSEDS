#include "HardwareSerial.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#define IMG_SIZE 45000

const char* ssid = "RoadSignNet";
const char* password = "12345678";
const char* master_ip = "192.168.4.1";  // Master’s default AP IP


JsonDocument status;
JsonDocument data;


void com_setup() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  //intial system data
  // data["message"] = String("Slow down!");
  // data["curr_sign"] = String("Stop");
  data["curr_sign_loc"] = String("/signpics/spaced_50.bin");
  data["curr_sign_car_distance"] = 150;
  data["lat"] = (float)-6.8;
  data["lon"] = (float)39.2;
  data["datetime"] = String("2025-05-21T12:00:00");
  data["speed"] = 102;

  // intial system status
  status["newSign"] = false;
  status["newPosition"] = false;
  status["newMessage"] = false;
  status["newsignal"] = false;
}

void getMessage() {
  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/message");
  int code = http.GET();
  if (code == 200) {
    String msg = http.getString();
    Serial.println("Message: " + msg);
  }
  http.end();
}

void getSigns() {
  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/signs");
  int code = http.GET();
  if (code == 200) {
    String json = http.getString();
    Serial.println("Signs: " + json);
  }
  http.end();
}

bool getdata() {
  bool success = false;
  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/data");
  int code = http.GET();
  if (code == 200) {
    String json = http.getString();
    Serial.println("Data received: " + json);
    DeserializationError error = deserializeJson(data, json);
    if (error) {
      success = false;
    } else {
      success = true;
    }
  }
  http.end();
  return success;
}


bool downloadImage() {
  HTTPClient http;
  bool ret = true;

  String imgloc = "/signpost?image=" + data["curr_sign_loc"].as<String>();
  String url = "http://" + String(master_ip) + imgloc;
  Serial.print("\n Requesting image :");
  Serial.print(imgloc);
  Serial.println("from the server \n");


  Serial.print("\nFinal url :\t");
  Serial.println(url);

  http.begin(url);
  int code = http.GET();

  if (code == 200) {
    File file = SPIFFS.open("/curr_sign.bin", FILE_WRITE);
    if (!file) {
      Serial.println("Failed to open file for writing");
      return false;
    }

    WiFiClient* stream = http.getStreamPtr();
    uint8_t buffer[512];
    int total = 0;

    while (http.connected() && stream->available()) {
      size_t size = stream->readBytes(buffer, sizeof(buffer));
      file.write(buffer, size);
      total += size;
    }

    file.close();
    Serial.printf("Image downloaded: %d bytes\n", total);
  } else {
    String rjson = http.getString();
    Serial.printf("HTTP Error: %d  response: %s\n ", code, rjson);
    ret = false;
  }

  http.end();
  return ret;
}


void update_sign_image() {
  bool success = downloadImage();  // Your logic to pull the image from the server
  if (success) {
    File file = SPIFFS.open("/curr_sign.bin", "r");

    if (!file) {
      Serial.println("[Error] Failed to open /sign.bin from SPIFFS.");
      memset(sign_buf, 0, IMG_SIZE);
    } else if (!file.available()) {
      Serial.println("[Error] File opened but no data available.");
      memset(sign_buf, 0, IMG_SIZE);
    } else if (file.size() < IMG_SIZE) {
      Serial.printf("[Error] File too small (%d bytes), expected at least %d.\n", file.size(), IMG_SIZE);
      memset(sign_buf, 0, IMG_SIZE);
    } else {
      size_t bytesRead = file.read(sign_buf, IMG_SIZE);

      if (bytesRead != IMG_SIZE) {
        Serial.printf("[Error] Read %d bytes, expected %d.\n", bytesRead, IMG_SIZE);
        memset(sign_buf, 0, IMG_SIZE);
      } else {
        for (int i = 0; i < IMG_W * IMG_H * 2; i += 2) {
          uint8_t tmp = sign_buf[i];
          sign_buf[i] = sign_buf[i + 1];
          sign_buf[i + 1] = tmp;
        }
        Serial.println("[Info] Image loaded successfully into buffer.");
      }
    }

    file.close();
  } else {
    Serial.println("[Info] Image download failed. Clearing image buffer.");
    memset(sign_buf, 0, IMG_SIZE);
  }

  lv_img_set_src(objects.sign_image, &sign_img);  // assuming sign_img_obj is already created
}


void getConfigurationFromServer() {
  HTTPClient http;
  String url = "http://" + String(master_ip) + "/config";

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("Received Config: " + payload);

    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload);
    if (error) {
      Serial.println("JSON parsing error!");
      http.end();
      return;
    }
    Serial.println();
    Serial.print("New configuration Obtained:");
    Serial.println(payload);
    // Fill the config struct
    config.contrast = doc["contrast"].as<int>();
    config.showdatetime = doc["showdatetime"].as<bool>();
    config.sound = doc["sound"].as<bool>();
    config.vibration = doc["vibration"].as<bool>();
    config.unit = doc["unit"].as<int>();

    Serial.println("Config updated from server.");
  } else {
    Serial.printf("Failed to get config, HTTP code: %d\n", httpCode);
  }

  http.end();
}

void sendConfigToServer() {
  JsonDocument doc;
  doc["contrast"] = 9;
  doc["showdatetime"] = true;
  doc["sound"] = true;
  doc["vibration"] = false;
  doc["unit"] = 1;

  String json;
  serializeJson(doc, json);

  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/config");
  http.addHeader("Content-Type", "application/json");
  int httpCode = http.POST(json);
  String response = http.getString();

  Serial.println("POST Code: " + String(httpCode));
  Serial.println("Response: " + response);
  http.end();
}

void getStatus() {
  HTTPClient http;

  http.begin("http://" + String(master_ip) + "/status");

  int code = http.GET();
  if (code == 200) {
    String json = http.getString();
    deserializeJson(status, json);
    Serial.println(json);
  }
  http.end();
}

//should run in the loop
void tick_com(void* pvParameters) {

  (void)pvParameters;
  for (;;) {}
}