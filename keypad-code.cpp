#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>


// ---------- LCD Setup ----------
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 if your LCD I2C has a different address


// ---------- Servo Setup ----------
Servo lockServo;
const int servoPin = 10;


// ---------- Keypad Setup ----------
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};


// Custom pin mapping
byte rowPins[ROWS] = {2, 3, 4, 5};    
byte colPins[COLS] = {6, 7, 8, 9};    


Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


// ---------- Password Setup ----------
String password = "AB12";
String inputPassword = "";


// ---------- Lock State ----------
bool isLocked = true;
unsigned long unlockTime = 0; // store time when unlocked


void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Locked");
 
  lockServo.attach(servoPin);
  lockServo.write(0); // 0 degrees = locked
}


void loop() {
  char key = keypad.getKey();
 
  if (key) {
    if (key == '#') { // '#' to enter password
      if (inputPassword == password) {
        if (isLocked) {
          // Unlock the lock
          isLocked = false;
          lcd.clear();
          lcd.print("Unlocked!");
          lockServo.write(90); // Move servo to unlock position
          unlockTime = millis(); // Start 3-second timer
        }
      } else {
        lcd.clear();
        lcd.print("Wrong Password");
        delay(1000);
        lcd.clear();
      }
      inputPassword = ""; // reset input
      lcd.setCursor(0,0);
      lcd.print(isLocked ? "System Locked" : "System Unlocked");
    } else if (key == '*') { // '*' to clear input
      inputPassword = "";
      lcd.setCursor(0,1);
      lcd.print("                "); // clear line
    } else { // Add key to input
      inputPassword += key;
      lcd.setCursor(0,1);
      lcd.print(inputPassword);
    }
  }


  // ---------- Auto-lock after 3 seconds ----------
  if (!isLocked && (millis() - unlockTime >= 3000)) {
    isLocked = true;
    lockServo.write(0); // Close lock
    lcd.clear();
    lcd.print("Locked!");
    lcd.setCursor(0,1);
    lcd.print("System Locked");
  }
}
