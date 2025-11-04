
// === pitches.h ===
#define NOTE_B0  31
#define NOTE_C1  33
#define NOTE_CS1 35
#define NOTE_D1  37
#define NOTE_DS1 39
#define NOTE_E1  41
#define NOTE_F1  44
#define NOTE_FS1 46
#define NOTE_G1  49
#define NOTE_GS1 52
#define NOTE_A1  55
#define NOTE_AS1 58
#define NOTE_B1  62
#define NOTE_C2  65
#define NOTE_CS2 69
#define NOTE_D2  73
#define NOTE_DS2 78
#define NOTE_E2  82
#define NOTE_F2  87
#define NOTE_FS2 93
#define NOTE_G2  98
#define NOTE_GS2 104
#define NOTE_A2  110
#define NOTE_AS2 117
#define NOTE_B2  123
#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_DS6 1245
#define NOTE_E6  1319
#define NOTE_F6  1397
#define NOTE_FS6 1480
#define NOTE_G6  1568
#define NOTE_GS6 1661
#define NOTE_A6  1760
#define NOTE_AS6 1865
#define NOTE_B6  1976
#define NOTE_C7  2093
#define NOTE_CS7 2217
#define NOTE_D7  2349
#define NOTE_DS7 2489
#define NOTE_E7  2637
#define NOTE_F7  2794
#define NOTE_FS7 2960
#define NOTE_G7  3136
#define NOTE_GS7 3322
#define NOTE_A7  3520
#define NOTE_AS7 3729
#define NOTE_B7  3951
#define NOTE_C8  4186
#define NOTE_CS8 4435
#define NOTE_D8  4699
#define NOTE_DS8 4978

// === Buzzer Tone Types ===
enum MessageType {
  SUCCESS,
  ERROR,
  ALERT,
  NOTIFICATION,
  SONG
};

// === Buzzer Pin ===
const int buzzerPin = 26;

// === Melody Arrays ===

// Success Tone
int success_melody[] = {
  NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5
};
int success_tempo[] = {
  8, 8, 8, 2
};

// Error Tone
int error_melody[] = {
  NOTE_E3, NOTE_E3, NOTE_E3, NOTE_D3, NOTE_D3, NOTE_C3
};
int error_tempo[] = {
  8, 8, 4, 8, 8, 4
};


// Alert Tone
int alert_melody[] = {
  NOTE_A4, NOTE_A4, NOTE_A4
};
int alert_tempo[] = {
  8, 8, 4
};

// Notification Tone
int notif_melody[] = {
  NOTE_B3, NOTE_D4, NOTE_E4, NOTE_D4
};
int notif_tempo[] = {
  4, 8, 8, 2
};


int bloodyMary_modify[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4,
  NOTE_C4, NOTE_C5, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_AS4,
  NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};

int BloodyMary_tempo[] = {
  4, 6, 4, 4, 4, 2,
  4, 6, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 4, 4,
  4, 4, 4, 4, 2
};

// === Function to Play Melody ===
void playMelody(int* melody, int* tempo, int length) {
  for (int i = 0; i < length; i++) {
    int duration = 1000 / tempo[i];
    tone(buzzerPin, melody[i], duration);
    delay(duration * 1.3); // Gap between notes
    // 
  }
}

// === Tone Dispatcher ===
void playToneByType(MessageType type) {
  switch (type) {
    case SUCCESS:
      playMelody(success_melody, success_tempo, sizeof(success_melody)/sizeof(int));
      break;
    case ERROR:
      playMelody(error_melody, error_tempo, sizeof(error_melody)/sizeof(int));
      break;
    case ALERT:
      playMelody(alert_melody, alert_tempo, sizeof(alert_melody)/sizeof(int));
      break;
    case NOTIFICATION:
      playMelody(notif_melody, notif_tempo, sizeof(notif_melody)/sizeof(int));
      break;
    case SONG:
    playMelody(bloodyMary_modify, BloodyMary_tempo, sizeof(bloodyMary_modify)/sizeof(int));
    break;
  }
  noTone(buzzerPin);
}

// === Setup ===
void tone_setup() {
  pinMode(buzzerPin, OUTPUT);
}

// === Loop (Idle) ===
// void loop() {
//   // In actual use, call playToneByType() on alert/event
//     // Test all tones with delays
//   playToneByType(SUCCESS);
//   delay(3000);
//   playToneByType(ERROR);
//   delay(3000);
//   playToneByType(ALERT);
//   delay(3000);
//   playToneByType(NOTIFICATION);
//   delay(3000);
//   playToneByType(SONG);
  
//   delay(4000);
// }
