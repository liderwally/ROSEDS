#include <WiFi.h>
#include <HTTPClient.h>
const char* ssid = "RoadSignNet";
const char* password = "12345678";
const char* master_ip = "192.168.4.1"; // Master’s default AP IP

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  getMessage();
  getSigns();
  getPosition();
  // getImage();
  delay(5000); // poll every 5s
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

void getPosition() {
  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/position");
  int code = http.GET();
  if (code == 200) {
    String json = http.getString();
    Serial.println("Position: " + json);
  }
  http.end();
}

void getImage(uint8_t * buffer) {
  HTTPClient http;
  http.begin("http://" + String(master_ip) + "/current_sign_image");
  int code = http.GET();
  if (code == 200) {
    WiFiClient *stream = http.getStreamPtr();
    size_t size = http.getSize();
    size_t readLen = stream->readBytes(buffer, min(size, sizeof(buffer)));
    Serial.println("Image received, size: " + String(readLen));
    // Optional: render to screen
  }
  http.end();
}

