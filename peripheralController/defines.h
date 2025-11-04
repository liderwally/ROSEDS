
// #define GPS_RX_PIN 22
// #define GPS_TX_PIN 21
#define GPS_RX_PIN 27
#define GPS_TX_PIN 14

#define GSM_RX_PIN 17
#define GSM_TX_PIN 16
#define GSM_RESET_PIN 15 

#define   SD_CS_PIN 5


const char* ssid = "RoadSignNet";
const char* password = "12345678";
const char* master_ip = "192.168.4.1";  // Master’s default AP IP

#define SQLITE_OMIT_LOAD_EXTENSION
#define SQLITE_OMIT_DEPRECATED
#define SQLITE_OMIT_PROGRESS_CALLBACK
#define SQLITE_OMIT_AUTOINIT