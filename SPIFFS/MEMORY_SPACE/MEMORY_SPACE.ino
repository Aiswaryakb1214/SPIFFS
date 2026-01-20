#include "FS.h"
#include "SPIFFS.h"

void setup() {
  Serial.begin(115200);
  
  if (!SPIFFS.begin(true)) {
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }
  
  Serial.println("\nSPIFFS Info:");
  
  // Get total and used bytes as integers
  uint32_t totalBytes = SPIFFS.totalBytes();
  uint32_t usedBytes = SPIFFS.usedBytes();
  uint32_t freeBytes = totalBytes - usedBytes;

  Serial.printf("Total Bytes: %u\n", totalBytes);
  Serial.printf("Used Bytes: %u\n", usedBytes);
  Serial.printf("Free Bytes: %u\n", freeBytes);

  // Alternative method using FSInfo struct (also works)
  // FSInfo fs_info;
  // SPIFFS.info(fs_info);
  // Serial.printf("Total Bytes (Info): %u\n", fs_info.totalBytes);
  // Serial.printf("Used Bytes (Info): %u\n", fs_info.usedBytes);
  // Serial.printf("Free Bytes (Info): %u\n", fs_info.totalBytes - fs_info.usedBytes);
}

void loop() {
  // Empty loop
}
