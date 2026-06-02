/*
Connect Bluetooth to control motor only work with 
android due to Serial Port Profile (SPP),

Wire Connection
🧠 HC-05 to Arduino (Uno or Mega):
HC-05 Pin	Arduino Pin
VCC	5V
GND	GND
TXD	RX (pin 0)*
RXD	TX (pin 1)*

🔌 L298N to Arduino and Motor:
L298N Pin	Connection
IN1	Arduino pin 8
IN2	Arduino pin 9
ENA	5V (or PWM pin like 10)
OUT1, OUT2	DC motor wires
12V	Motor power supply
GND	Common ground

***
Bluetooth Connection 
Option 1: Using Android Phone
🔧 Step-by-Step Guide:
    Install App:
        Download Serial Bluetooth Terminal from Google Play:
        https://play.google.com/store/apps/details?id=de.kai_morich.serial_bluetooth_terminal
    Pair with HC-05:
        Power your Arduino + HC-05 setup.
        Open your phone's Bluetooth settings.
        Find and pair with HC-05 (default PIN is 1234 or 0000).
    Connect in App:
        Open Serial Bluetooth Terminal.
        Tap the three-dot menu → "Devices".
        Select HC-05 from the list.
        It will connect (you'll see "Connected").

    Send Commands:
        Type F, B, or S in the input box.
        Tap the send (paper plane) icon.
        Arduino receives the command and controls the motor accordingly.
***
*/


// Motor control pins
#define IN1 8
#define IN2 9
#define ENA 10

// Green LED pin
#define GREEN_LED 7

char command;

// LED blinking control
bool blinkLED = false;
unsigned long previousMillis = 0;
const long interval = 500; // Blink every 500 ms

// Motor speed (0-255)
int motorSpeed = 200;

// Current motor state: 'F' = forward, 'B' = backward, 'S' = stopped
char motorState = 'S';

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW);

  Serial.begin(9600); // HC-05 default baud rate
  Serial.println("Ready to receive commands.");
}

// Move motor forward with current speed
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, motorSpeed);
}

// Move motor backward with current speed
void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, motorSpeed);
}

// Stop motor
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}

// Toggle LED blinking state
void toggleBlink() {
  blinkLED = !blinkLED;
  if (blinkLED) {
    Serial.println("Green LED blinking: ON");
  } else {
    Serial.println("Green LED blinking: OFF");
    digitalWrite(GREEN_LED, LOW);
  }
}

void loop() {
  // Check for Bluetooth command
  if (Serial.available()) {
    command = Serial.read();

    switch (command) {
      case 'F':
        motorState = 'F';
        Serial.print("Motor moving forward at speed: ");
        Serial.println(motorSpeed);
        break;
      case 'B':
        motorState = 'B';
        Serial.print("Motor moving backward at speed: ");
        Serial.println(motorSpeed);
        break;
      case 'S':
        motorState = 'S';
        Serial.println("Motor stopped");
        break;
      case 'G':
        toggleBlink();
        break;
      case '+': // Increase speed by 20, max 255
        motorSpeed += 20;
        if (motorSpeed > 255) motorSpeed = 255;
        Serial.print("Speed increased to: ");
        Serial.println(motorSpeed);
        break;
      case '-': // Decrease speed by 20, min 0
        motorSpeed -= 20;
        if (motorSpeed < 0) motorSpeed = 0;
        Serial.print("Speed decreased to: ");
        Serial.println(motorSpeed);
        break;
      default:
        // Ignore unknown commands, don't stop motor here
        break;
    }
  }

  // Apply motor state continuously
  switch (motorState) {
    case 'F':
      moveForward();
      break;
    case 'B':
      moveBackward();
      break;
    case 'S':
      stopMotor();
      break;
  }

  // Handle green LED blinking
  if (blinkLED) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      digitalWrite(GREEN_LED, !digitalRead(GREEN_LED));
    }
  }
}
