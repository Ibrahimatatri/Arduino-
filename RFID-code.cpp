#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


#define SS_PIN 10      // RFID SDA
#define RST_PIN 9      // RFID RST
#define SERVO_PIN 6    // Servo signal pin


MFRC522 rfid(SS_PIN, RST_PIN);
Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address may be 0x3F on some displays


void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();


  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Insert Card");


  // Servo setup
  myServo.attach(SERVO_PIN);
  myServo.write(0);    // Closed


  Serial.println("Waiting for RFID card...");
}


void loop() {


  // Show standby message
  lcd.setCursor(0, 0);
  lcd.print("Insert Card     ");


  // Check for RFID card
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;


  Serial.println("Card detected!");
  lcd.setCursor(0, 0);
  lcd.print("Card Detected   ");


  // Open door
  lcd.setCursor(0, 1);
  lcd.print("Door Open       ");
  myServo.write(90);
  delay(3000);


  // Close door
  lcd.setCursor(0, 1);
  lcd.print("Door Closed     ");
  myServo.write(0);
  Serial.println("Door closed.");


  delay(1000);


  // Stop multiple reads
  rfid.PICC_HaltA();
}
