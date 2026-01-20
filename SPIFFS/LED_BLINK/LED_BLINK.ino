#include "SPIFFS.h"

#define LED_PIN 2
const char* filePath = "/log.txt";

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  delay(1000);

  // -------- SPIFFS INIT --------
  if (!SPIFFS.begin(true)) {
    Serial.println("❌ SPIFFS Mount Failed");
    return;
  }
  Serial.println("✅ SPIFFS Mounted");

  Serial.println("\n📌 Commands:");
  Serial.println("w → Write data");
  Serial.println("r → Read data");
  Serial.println("c → Clear file");
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'w') {
      writeLog("Data saved by user");
    }
    else if (cmd == 'r') {
      readLog();
    }
    else if (cmd == 'c') {
      clearLog();
    }
  }
}

// -------- WRITE FUNCTION --------
void writeLog(const char* msg) {
  digitalWrite(LED_PIN, HIGH);

  File file = SPIFFS.open(filePath, "a");  // append
  if (!file) {
    Serial.println("❌ Write failed");
    return;
  }

  file.println(msg);
  file.close();

  Serial.println("✅ Data written to SPIFFS");
  digitalWrite(LED_PIN, LOW);
}

// -------- READ FUNCTION --------
void readLog() {
  File file = SPIFFS.open(filePath, "r");
  if (!file) {
    Serial.println("❌ No file found");
    return;
  }

  Serial.println("\n📄 Stored Data:");
  while (file.available()) {
    Serial.write(file.read());
  }
  Serial.println();
  file.close();
}

// -------- CLEAR FUNCTION --------
void clearLog() {
  SPIFFS.remove(filePath);
  Serial.println("🗑 File cleared");
}
