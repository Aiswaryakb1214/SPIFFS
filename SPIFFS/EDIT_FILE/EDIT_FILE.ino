#include "SPIFFS.h"
#include <WiFi.h> // WiFi library is often included in web server projects using SPIFFS

void setup() {
  Serial.begin(115200);
  delay(1000); 

  if (!SPIFFS.begin(true)) {
    Serial.println("An error has occurred while mounting SPIFFS");
    return;
  }
  Serial.println("SPIFFS mounted successfully");

  const char* testFilePath = "/test.txt"; 

  if (SPIFFS.exists(testFilePath)) {
    Serial.println("File already exists");

    // ✅ APPEND CONTENT HERE
    appendFile(testFilePath, "Hello Aiswarya");

    // Read updated file
    readFile(testFilePath);

  } else {
    Serial.println("File does not exist. Creating it now.");

    writeFile(testFilePath, "Hello,This is Aiswarya");
    readFile(testFilePath);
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
void appendFile(const char * path, const char * message){
  Serial.printf("Appending to file: %s\n", path);
  File file = SPIFFS.open(path, "a"); // a = append
  if(!file){
    Serial.println("Failed to open file for appending");
    return;
  }
  file.println(message);
  file.close();
}

