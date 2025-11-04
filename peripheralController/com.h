#include "SD.h"
#include "HardwareSerial.h"

void updateSysStatus() {
  //status
  if (status["newSign"]) {
    data["message"] = String(curr_roadsign.signmessage);
    data["curr_sign"] = String(curr_roadsign.signname);
    data["curr_sign_loc"] = String(curr_roadsign.signlocation);
    data["curr_sign_car_distance"] = (int)haversine(
      (double)curr_roadsign.loclat,
      (double)curr_roadsign.loclong,
      (double)get_var_latitude(),
      (double)get_var_longitude());

    data["lat"] = get_var_latitude();
    data["lon"] = get_var_longitude();
    data["datetime"] = String(get_var_datetime_str());
    data["speed"] = get_var_current_speed();
  }

  // if () {  //newMessage
  // }

  // uint8_t gsmsgnl = gsm.signalQuality();
  // if (get_var_gsm_signal() != gsmsgnl) {  //newSignal
  //   status["newsignal"] = true;
  //   set_var_gsm_signal(gsmsgnl);
  // }
};

void server_setup() {




  WiFi.softAP(ssid, password);
  WiFi.softAPConfig(IPAddress(master_ip), IPAddress(master_ip), IPAddress("255.255.255.0"));


  // server.on("/message", HTTP_GET, [](AsyncWebServerRequest *req) {
  //   req->send(200, "text/plain", data["message"].as<String>());
  //   status["newMessage"] = false;
  // });

  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *req) {
    String statacontent;
    updateSysStatus();
    serializeJson(status, statacontent);

    Serial.println();
    Serial.print("Status sent to client: ");
    Serial.println(statacontent);

    req->send(200, "text/plain", statacontent);
    status["newSign"] = false;
    status["newPosition"] = false;
    status["newMessage"] = false;
    status["newsignal"] = false;
  });

  server.on("/signlists", HTTP_GET, [](AsyncWebServerRequest *req) {
    String signlistJson = "";
    //////////////////////////to be continued later/////////////////////////////
    req->send(200, "application/json", signlistJson);
  });

  server.on("/data", HTTP_GET, [](AsyncWebServerRequest *req) {
    
    // data["message"] = String(get_var_current_msg());
    // data["curr_sign"] = String(get_var_curr_sign_text());
    data["curr_sign_loc"] =    String("/signpics/spaced_15.bin"); // String(get_var_curr_sign_loc());
    // data["curr_sign_car_distance"] = (int)get_var_sign_car_distance();
    // data["lat"] = get_var_latitude();
    // data["lon"] = get_var_longitude();
    // data["datetime"] = String(get_var_datetime_str());
    // data["speed"] = get_var_current_speed();
    // data["gsmSignal"] = get_var_gsm_signal();
    updateSysStatus();
    String loc  = String(curr_roadsign.signlocation);
    data["curr_sign_loc"] = loc;
    Serial.println();
    Serial.print("Img location sent to client:");
    Serial.println(loc);

    String datajson;

    ArduinoJson::serializeJson(data, datajson);
    Serial.println();
    Serial.print("Data sent to client: ");
    Serial.println(datajson);
    req->send(200, "application/json", datajson);
  });

  // server.on("/current_sign_image", HTTP_GET, [](AsyncWebServerRequest *req) {
  //   req->send_P(200, "application/octet-stream", signImage, sizeof(signImage));
  //   status["newSign"] = false;
  // });

  // server.on("/sign.bin", HTTP_GET, [](AsyncWebServerRequest *request) {
  //   String currsignloc = data["curr_sign_loc"].as<String>();

  //   File file = SPIFFS.open(currsignloc.c_str(), "r");
  //   if (!file || file.size() == 0) {
  //     request->send(404, "text/plain", "File not found");
  //     return;
  //   }
  //   request->send(file, "application/octet-stream");
  // });

  server.on("/signpost", HTTP_GET, [](AsyncWebServerRequest *request) {
    // if (!request->hasParam("image")) {
    //   request->send(400, "text/plain", "Missing image parameter");
    //   return;
    // }

    String imagePath = (request->hasParam("image"))? String(request->getParam("image")->value()): "/sd/signpics/spaced_15.bin";
    if (!imagePath.startsWith("/")) imagePath = "/" + imagePath;

    // imagePath = "/sd"+ imagePath;

    Serial.print("Client requesting image :\n");
    Serial.println(imagePath);


    File file = SD.open(imagePath, "r");
    if (!file || file.size() == 0) {
      request->send(404, "text/plain", "File not found");
      Serial.println("Client requesting image not found!\n");
      return;
    }

    request->send(file, "application/octet-stream");
    status["newSign"] = false;
  });

  // Return config as JSON
  server.on("/config", HTTP_GET, [](AsyncWebServerRequest *request) {
    JsonDocument doc;
    doc["contrast"] = userConfig.contrast;
    doc["showdatetime"] = userConfig.showdatetime;
    doc["sound"] = userConfig.sound;
    doc["vibration"] = userConfig.vibration;
    doc["unit"] = userConfig.unit;

    String response;
    serializeJson(doc, response);
    request->send(200, "application/json", response);
  });


  // Accept JSON and update config
  server.on(
    "/config", HTTP_POST, [](AsyncWebServerRequest *request) {}, NULL,
    [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
      JsonDocument doc;
      if (deserializeJson(doc, data, len)) {
        request->send(400, "application/json", "{\"error\":\"Bad JSON\"}");
        return;
      }

      if (doc.containsKey("contrast")) setSetting("contrast", String(doc["contrast"].as<int>()));
      if (doc.containsKey("showdatetime")) setSetting("showdatetime", doc["showdatetime"].as<bool>() ? "true" : "false");
      if (doc.containsKey("sound")) setSetting("sound", doc["sound"].as<bool>() ? "true" : "false");
      if (doc.containsKey("vibration")) setSetting("vibration", doc["vibration"].as<bool>() ? "true" : "false");
      if (doc.containsKey("unit")) setSetting("unit", String(doc["unit"].as<int>()));

      updateConfigFromDB();  // Sync to struct
      request->send(200, "application/json", "{\"status\":\"Config saved\"}");
    });

  server.begin();
}
