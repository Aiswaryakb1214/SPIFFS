#include "SPIFFS.h"
#include <WiFi.h> // WiFi library is often included in web server projects using SPIFFS

void setup() {
  Serial.begin(115200);
  // Wait for Serial connection
  delay(1000); 

  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("An error has occurred while mounting SPIFFS");
    return;
  }
  Serial.println("SPIFFS mounted successfully");

  // Define file path
  const char* testFilePath = "/test.txt"; 

  // 1. Check if the file exists
  if (SPIFFS.exists(testFilePath)) {
    Serial.print(testFilePath);
    Serial.println(" already exists.");
    // Read the existing file content
    readFile(testFilePath);
  } else {
    Serial.print(testFilePath);
    Serial.println(" does not exist. Creating it now.");
    // Create and write to the file
    writeFile(testFilePath, "Hello,This is Aiswarya");
  }
}

void loop() {
  // Nothing needed in the loop for this example
}

// Function to read a file
void readFile(const char * path){
  Serial.printf("Reading file: %s\n", path);
  File file = SPIFFS.open(path, "r");
  if(!file){
    Serial.println("Failed to open file for reading");
    return;
  }
  Serial.print("Read from file: ");
  while(file.available()){
    Serial.write(file.read());
  }
  Serial.println(); // Newline after content
  file.close();
}

// Function to write to a file (creates if it doesn't exist, overwrites if it does)
void writeFile(const char * path, const char * message){
  Serial.printf("Writing file: %s\n", path);
  File file = SPIFFS.open(path, "w");
  if(!file){
    Serial.println("Failed to open file for writing");
    return;
  }
  if(file.print(message)){
    Serial.println("File written successfully");
  } else {
    Serial.println("Write failed");
  }
  file.close();
}
