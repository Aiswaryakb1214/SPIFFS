#include "SPIFFS.h"

void setup() {
  Serial.begin(115200);

  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) { // 'true' attempts to format if mount fails
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }
  Serial.println("SPIFFS mounted successfully");

  // Create a dummy file to ensure one exists for the example (optional)
  File file = SPIFFS.open("/test.txt", FILE_WRITE);
  if (file) {
    file.println("Some content to delete.");
    file.close();
    Serial.println("File /test.txt created for demonstration.");
  }

  // --- Deleting the file ---
  const char* fileToDelete = "/test.txt";
  if (SPIFFS.remove(fileToDelete)) {
    Serial.printf("File %s deleted successfully\n", fileToDelete);
  } else {
    Serial.printf("Error deleting file %s\n", fileToDelete);
  }

  // Verify deletion by trying to open the file
  if (!SPIFFS.open(fileToDelete, "r")) {
    Serial.println("Verification: File is gone.");
  }
}

void loop() {
  // Your main code runs here
}
