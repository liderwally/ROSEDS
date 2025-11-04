
#include <GSMSimSMS.h>
#include <SoftwareSerial.h>

#define GSM_RX_PIN 17
#define GSM_TX_PIN 16
#define GSM_RESET_PIN 15 


//gps variables
constexpr int IUTBITRATE = 9600;
constexpr EspSoftwareSerial::Config swSerialConfig = EspSoftwareSerial::SWSERIAL_8N1;
constexpr int BLOCKSIZE = 16;

//gsm serial object
EspSoftwareSerial::UART gsmSerial;

GSMSimSMS gsm(gsmSerial);
static volatile int num = 0;

void setup() {
	Serial.begin(115200); // If you dont change module baudrate, it comes with auto baudrate.

	while(!Serial) {
		; // wait for module for connect.
	}

	gsmSerial.begin(IUTBITRATE, swSerialConfig, GSM_RX_PIN, GSM_TX_PIN, false);

	// Init module...
	gsm.init(); // use for reseting module. Use it if you dont have any valid reason.
  gsm.echoOn();
	// Module Manifacturer
	Serial.print("Module Manifacturer... ");
	Serial.println(gsm.moduleManufacturer());
	delay(1000);

	// Module Manifacturer
	Serial.print("Module Model... ");
	Serial.println(gsm.moduleModel());
	delay(1000);

	// Module Manifacturer
	Serial.print("Module Revision... ");
	Serial.println(gsm.moduleRevision());
	delay(1000);

	// Module Manifacturer
	Serial.print("Module IMEI... ");
	Serial.println(gsm.moduleIMEI());
	delay(1000);

	Serial.print("Set Phone Function... ");
  Serial.println(gsm.setPhoneFunc(1));
  delay(1000);

  Serial.print("is Module Registered to Network?... ");
  Serial.println(gsm.isRegistered());
  delay(1000);

  Serial.print("Signal Quality... ");
  Serial.println(gsm.signalQuality());
  delay(1000);

  Serial.print("Operator Name... ");
  Serial.println(gsm.operatorNameFromSim());
  delay(1000);



  Serial.print("Init sms... ");
  Serial.println(gsm.initSMS()); // Its optional but highly recommended. Some function work with this function.
  delay(1000);

  Serial.print("List Unread sms... ");
  Serial.println(gsm.list(true)); // Its optional but highly recommended. Some function work with this function.
  delay(1000);

  
  Serial.print("SMS to any number... ");
  Serial.println(gsm.send("+255714494864", "hi there, you okay?")); // only use ascii chars please
  //delay(1000);

  // For other methods please look at readme.txt file.

  Serial.println("Begin to listen incoming messages...");

}

void loop() {
	
	// Use your Serial interface...
	if(gsmSerial.available()) {
		      String buffer = "";
      buffer = gsmSerial.readString();
      num = num + 1;
      Serial.print(num);
      Serial.print(". ");
      //Serial.println(buffer);

      /**/
      // This example for how you catch incoming calls.
      if(buffer.indexOf("+CMTI:") != -1) {
        
        Serial.print("SMS Index No... ");
        int indexno = gsm.indexFromSerial(buffer);
        Serial.println(indexno);

        Serial.print("Who send the message?...");
        Serial.println(gsm.getSenderNo(indexno));

        Serial.print("Read the message... ");
        Serial.println(gsm.readFromSerial(buffer));
      } else {
        Serial.println(buffer);
      }
      
	}
	
	// put your main code here, to run repeatedly:
}