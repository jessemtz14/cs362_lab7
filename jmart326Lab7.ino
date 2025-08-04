/*
Name: Alisha Zaidi
UIN: 667393233
netID: azaid5@uic.edu
Name: Jesse Martinez
UIN: 658653608
netID: jmart326@uic.edu
TA: Jonathan
Lab07 - Three Blinking Lights
Description:Be able to have two Arduinos communicate with each other.
Assumption: using SunFounder Project Complete Starter Kit, pins for
LED in 13 and pushButton in 12
connected to different Arduino via Serial
Reference: Used the links from lab writeup as well as a few other websites.
*/
// Arduino Code for Both Arduinos

// Pin definitions
const int buttonPin = 4;     // Button pin for Arduinos
const int ledPin = 8;        // LED pin for Arduinos
const int serialTxPin = 1;    // Serial TX pin (connects to RX pin on the other Arduino)
const int serialRxPin = 0;    // Serial RX pin (connects to TX pin on the other Arduino)

// Variables
int buttonState = 1;     // Current state of the button
//bool lastButtonState = false; // Previous state of the button
bool ledState = false;
unsigned long debounceDelay = 50; // Debounce time in milliseconds
unsigned long lastDebounceTime = 0; // Last time the button state was toggled

// Button identifiers
const int buttonID = 1; // Button ID for Arduinos
const int ledID = 2;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);  // Set button pin 1 as input with internal pull-up resistor
  pinMode(ledPin, OUTPUT);  // Set LED pin 1 as output
  pinMode(serialTxPin, OUTPUT);  // Set serial TX pin as output
  pinMode(serialRxPin, INPUT);   // Set serial RX pin as input
  Serial.begin(9600);  // Start serial communication at 9600 baud
}

void loop() {
  // Read the state of button 1 into a local variable:
  int reading = digitalRead(buttonPin); //left button
  //Serial.println("button was pressed");

  

  // Check if the debounce delay has passed for button :
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Update the button state if it has changed:
    if (reading != buttonState) {
      buttonState = reading;
      // Send button 2 state and ID to the other Arduino
      if(buttonState == 1){
        Serial.write(buttonState);
       // digitalWrite(ledPin, HIGH);
      }
    }
  }
   buttonState = reading;

  // Read serial data from the other Arduino
  while (Serial.available() > 0) {
    int receivedID = Serial.read(); // Convert ASCII to integer
  
    // Toggle external LED based on received value and ID
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
 


}
