bool ensure_curr_sign_bin_present() {
  const char* path = "/curr_sign.bin";

  // Try to open file in read mode
  File file = SPIFFS.open(path, "r");

  if (!file || file.size() == 0) {
    Serial.println("[SPIFFS] /curr_sign.bin not found or empty!");

    // Optionally, create a blank buffer (e.g., black image)
    const size_t IMG_SIZE = 150 * 150 * 2;  // for RGB565
    uint8_t emptyBuf[IMG_SIZE] = { 0 };

    // Recreate the file
    file = SPIFFS.open(path, "w");
    if (!file) {
      Serial.println("[SPIFFS] Failed to create /curr_sign.bin");
      return false;
    }

    size_t written = file.write(emptyBuf, IMG_SIZE);
    file.close();

    if (written != IMG_SIZE) {
      Serial.println("[SPIFFS] Failed to write full empty image");
      return false;
    }

    Serial.println("[SPIFFS] /curr_sign.bin recreated with blank data");
    return true;
  }

  Serial.println("[SPIFFS] /curr_sign.bin exists and is valid");
  file.close();
  return true;
}

// ✅ How to Use
// Call it once during setup:

// cpp
// Copy
// Edit
// void setup() {
//   Serial.begin(115200);
//   if (!SPIFFS.begin(true)) {
//     Serial.println("SPIFFS mount failed!");
//     return;
//   }

//   ensure_curr_sign_bin_present();
// }