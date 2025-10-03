
// Receiver Code
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE, CSN
RF24 radio(7, 8);

// Address through which the modules communicate
const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    char text[32] = {0};
    radio.read(&text, sizeof(text));
    text[31] = '\0'; // Ensure null-termination
    Serial.println(text);
  }
}
