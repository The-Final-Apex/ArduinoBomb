#include <IRremote.h>

#define IR_RECEIVE_PIN 11

const int button1 = 2; // Arm
const int button2 = 3; // Confirm arm
const int button3 = 4; // Start disarm
const int button4 = 5; // Confirm disarm
const int buzzer = 6;

uint32_t lastCode = 0;
unsigned long lastTime = 0;
const unsigned long debounceDelay = 1000;

unsigned long lastBeep = 0;
bool ticking = false;
bool armed = false;
bool disarmingMode = false;
int disarmAttempts = 0;

uint16_t enteredCode[3];
uint16_t disarmCode[3];
int codeIndex = 0;

bool isDisarming = false;
int disarmIndex = 0;


void setup() {
  Serial.begin(9600);
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  pinMode(button4, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("Airsoft Bomb System Ready!");
}

void loop() {
  if (digitalRead(button1) == LOW && !armed) {
    Serial.println("Entering arm code...");
    codeIndex = 0;
    while (codeIndex < 3) {
      if (IrReceiver.decode()) {
        enteredCode[codeIndex] = IrReceiver.decodedIRData.command;
        Serial.print("Captured IR: ");
        Serial.println(enteredCode[codeIndex]);
        codeIndex++;
        IrReceiver.resume();
        delay(500); // debounce
      }
    }
  }

  if (digitalRead(button2) == LOW && !armed && codeIndex == 3) {
    for (int i = 0; i < 3; i++) {
      disarmCode[i] = enteredCode[i];
    }
    Serial.println("Bomb armed with IR code!");
    armed = true;
    ticking = true;
    disarmAttempts = 0;
    delay(500);
  }

  if (armed && ticking && millis() - lastBeep > 1000) {
    lastBeep = millis();
    tone(buzzer, random(1000, 2000), 100);
  }

  if (digitalRead(button3) == LOW && armed && !disarmingMode) {
    Serial.println("Start disarming: Enter 3 IR codes");
    disarmingMode = true;
    codeIndex = 0;
  }

  if (disarmingMode && codeIndex < 3) {
    if (IrReceiver.decode()) {
        uint32_t rawCode = IrReceiver.decodedIRData.decodedRawData;
    
        // If not invalid or repeat, and not a duplicate within debounce time
        if (rawCode != 0xFFFFFFFF && rawCode != 0x0 &&
            (rawCode != lastCode || (millis() - lastTime) > debounceDelay)) {
    
          Serial.print("Captured IR: ");
          Serial.println(rawCode, HEX);
    
          lastCode = rawCode;
          lastTime = millis();
    
          // Store or compare IR code here
        }
    
        IrReceiver.resume();  // Ready for next
      }
  
    }
  
    if (digitalRead(button4) == LOW && disarmingMode && codeIndex == 3) {
      bool correct = true;
      for (int i = 0; i < 3; i++) {
        if (enteredCode[i] != disarmCode[i]) {
          correct = false;
          break;
        }
    }

    if (correct) {
      disarmed();
    } else {
      disarmAttempts++;
      Serial.println("Incorrect code!");
      if (disarmAttempts >= 3) {
        explode();
      } else {
        Serial.print("Attempts left: ");
        Serial.println(3 - disarmAttempts);
        disarmingMode = false;
      }
    }
    codeIndex = 0;
    delay(500);
  }
}

void explode() {
  Serial.println("💥 BOOM! The bomb exploded.");
  ticking = false;
  for (int i = 0; i < 10; i++) {
    tone(buzzer, 2000);
    delay(100);
    noTone(buzzer);
    delay(100);
  }
  while (true); // Lock
}

void disarmed() {
  Serial.println("🎉 Bomb defused successfully!");
  ticking = false;
  for (int i = 0; i < 3; i++) {
    tone(buzzer, 800, 150);
    delay(200);
  }
  disarmingMode = false;
  armed = false;
}
