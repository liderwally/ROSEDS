#include "HardwareSerial.h"

void refreshGPsInfo() {

  Serial.print(F("Location: "));
  if (gps.location.isValid()) {
    Serial.print(gps.location.lat(), 6);
    set_var_latitude(gps.location.lat());
    Serial.print(F(","));
    Serial.print(gps.location.lng(), 6);
    set_var_longitude(gps.location.lng());
  } else {
    Serial.print(F("LOCATION IS INVALID"));
  }

  Serial.print(F("  Date/Time: "));
  if (gps.date.isValid()) {
    Serial.print(gps.date.month());
    Serial.print(F("/"));
    Serial.print(gps.date.day());
    Serial.print(F("/"));
    Serial.print(gps.date.year());
  } else {
    Serial.print(F("DATE IS INVALID"));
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
    Serial.print(F("TIME IS INVALID"));
  }

  Serial.print(F(" "));
  if (gps.speed.isValid()) {
    if (gps.time.hour() < 10) Serial.print(F("0"));
    Serial.print(gps.speed.value());

  } else {
    Serial.print(F("SPEED IS INVALID"));
  }
  char datetimestr[28];
  if (gps.date.isValid() && gps.time.isValid()) {
    snprintf(datetimestr, 35, "%2d/%2d/%4d  %2d:%2d:%2d ", gps.date.day(), gps.date.month(), gps.date.year(), gps.time.hour(), gps.time.minute(), gps.time.second());
    Serial.println(datetimestr);
    set_var_datetime_str(datetimestr);
  }
  Serial.println();
}

void tick_gps() {
  if (gpsSerial.available() > 0) {
    if (gps.encode(gpsSerial.read())) {
      refreshGPsInfo();
    }
  }
}


//////////////////////////////////////////////////////////////////////////
///////////////////  GSM     /////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////


// void gsm_setup(){
// 	// Init module...
// 	gsm.init(); // use for reseting module. Use it if you dont have any valid reason.
//   gsm.echoOn();
// 	// Module Manifacturer
// 	Serial.print("Module Manifacturer... ");
// 	Serial.println(gsm.moduleManufacturer());
// 	delay(1000);

// 	// Module Manifacturer
// 	Serial.print("Module Model... ");
// 	Serial.println(gsm.moduleModel());
// 	delay(1000);

// 	// Module Manifacturer
// 	Serial.print("Module Revision... ");
// 	Serial.println(gsm.moduleRevision());
// 	delay(1000);

// 	// Module Manifacturer
// 	Serial.print("Module IMEI... ");
// 	Serial.println(gsm.moduleIMEI());
// 	delay(1000);

// 	Serial.print("Set Phone Function... ");
//   Serial.println(gsm.setPhoneFunc(1));
//   delay(1000);

//   Serial.print("is Module Registered to Network?... ");
//   Serial.println(gsm.isRegistered());
//   delay(1000);

//   Serial.print("Signal Quality... ");
//   Serial.println(gsm.signalQuality());
//   delay(1000);

//   Serial.print("Operator Name... ");
//   Serial.println(gsm.operatorNameFromSim());
//   delay(1000);

//   // Serial.print("Init sms... ");
//   // Serial.println(gsm.initSMS());
//   // delay(1000);


// }

// bool sendSMS(char *number, char *message){
//   Serial.print("Sending SMS ... ");
//   bool rtrn = gsm.send(number, message); // only use ascii chars please
//   delay(1000);
//   return rtrn;
// }