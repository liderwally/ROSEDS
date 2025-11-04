#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

const char* ssid = "RoadSignNet";
const char* password = "12345678";

AsyncWebServer server(80);

// Example data
JsonDocument status;
  // // Add an array
  // JsonArray data = doc["data"].to<JsonArray>();
  // data.add(48.756080);
  // data.add(2.302038);

String message = "Slow down!";
String signsJson = R"(["Stop","Speed Limit","Yield"])";
String positionJson = R"({"lat":-6.8,"lon":39.2,"datetime":"2025-05-21T12:00:00"})";
uint8_t signImage[150 * 150 * 2]; // Fill with real image data later

void setup() {

  status["newSign"] = false;
  status["newPosition"] = false;
  status["newMessage"] = false;

  Serial.begin(115200);
  WiFi.softAP(ssid, password);

  server.on("/message", HTTP_GET, [](AsyncWebServerRequest *req){
    req->send(200, "text/plain", message);
  });

  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *req){
    String content;
    serializeJson(status, content);
    req->send(200, "text/plain", content);
  });

  server.on("/signs", HTTP_GET, [](AsyncWebServerRequest *req){
    req->send(200, "application/json", signsJson);
  });

  server.on("/position", HTTP_GET, [](AsyncWebServerRequest *req){
    req->send(200, "application/json", positionJson);
  });

  server.on("/current_sign_image", HTTP_GET, [](AsyncWebServerRequest *req){
    req->send_P(200, "application/octet-stream", signImage, sizeof(signImage));
  });

  server.begin();

  signImage[150] = 2;
}


void loop(){
  
}
