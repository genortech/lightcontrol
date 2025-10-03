
// Transmitter Code
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE, CSN
RF24 radio(7, 8); 

// Address through which the modules communicate
const byte address[6] = "00001";

// Button Pin
const int buttonPin = 2;

void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    const char text[] = "Button Pressed";
    bool success = radio.write(&text, sizeof(text));
    if (success) {
      Serial.println("Sent successfully");
    } else {
      Serial.println("Send failed");
    }
    delay(1000); // Debounce delay
  }
}
