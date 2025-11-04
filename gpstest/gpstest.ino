#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

#if defined(ESP32)
#define D8 (5)
#define D5 (18)
#define D7 (23)
#define D6 (19)
#define RX (16)
#define TX (17)

#endif


constexpr int IUTBITRATE = 9600;


#define GPS_RX_PIN 27
#define GPS_TX_PIN 14

// constexpr uint32_t hwSerialConfig = ::SERIAL_8N1;
constexpr int BLOCKSIZE = 16;

TinyGPSPlus gps;
HardwareSerial& ss(Serial2);


void setup() {
  Serial.begin(9600);
  ss.begin(IUTBITRATE, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN, false);
  ss.setRxBufferSize(2 * BLOCKSIZE);
  Serial.println(PSTR("Loopback example for EspEspSoftwareSerial"));
}


void loop() {
  // This sketch displays information every time a new sentence is correctly encoded.
  while (ss.available() > 0) {
    if (gps.encode(ss.read()))
      displayInfo();
  }



  // if (millis() > 5000 && gps.charsProcessed() < 10)
  // {
  //   Serial.println(F("No GPS detected: check wiring."));
  //   while(true);
  // }
}

void displayInfo() {
  Serial.print(F("Location: "));
  if (gps.location.isValid()) {
    Serial.print(gps.location.lat(), 6);
    Serial.print(F(","));
    Serial.print(gps.location.lng(), 6);
  } else {
    Serial.print(F("INVALID"));
  }

  Serial.print(F("  Date/Time: "));
  if (gps.date.isValid()) {
    Serial.print(gps.date.month());
    Serial.print(F("/"));
    Serial.print(gps.date.day());
    Serial.print(F("/"));
    Serial.print(gps.date.year());
  } else {
    Serial.print(F("INVALID"));
  }

  Serial.print(F(" "));
  if (gps.time.isValid()) {
    if (gps.time.hour() < 10) Serial.print(F("0"));
    Serial.print(gps.time.hour());
    Serial.print(F(":"));
    if (gps.time.minute() < 10) Serial.print(F("0"));
    Serial.print(gps.time.minute());
    Serial.print(F(":"));
    if (gps.time.second() < 10) Serial.print(F("0"));
    Serial.print(gps.time.second());
    Serial.print(F("."));
    if (gps.time.centisecond() < 10) Serial.print(F("0"));
    Serial.print(gps.time.centisecond());
  } else {
    Serial.print(F("INVALID"));
  }

  Serial.println();
}
