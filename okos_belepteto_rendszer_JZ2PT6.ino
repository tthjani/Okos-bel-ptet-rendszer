#include <Servo.h>
#include <Keypad.h>
#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);
Servo kapuSzervo;

const int zoldLED = 2;
const int pirosLED = 3;
const int hangszoro = 4;
const int szervoPin = 5;

const byte ROWS = 4; 
const byte COLS = 4; 
char gombok[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {13, 12, 11, 10}; 
byte colPins[COLS] = {9, 8, 7, 6}; 

Keypad billentyuzet = Keypad(makeKeymap(gombok), rowPins, colPins, ROWS, COLS);

String helyesKod = "1234";
String beutottKod = "";

void setup() {
  pinMode(zoldLED, OUTPUT);
  pinMode(pirosLED, OUTPUT);
  pinMode(hangszoro, OUTPUT);
  
  kapuSzervo.attach(szervoPin);
  kapuSzervo.write(0);
  
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Rendszer inditas");
  delay(2000);
  alapAllapot();
}

void loop() {
  char lenyomottGomb = billentyuzet.getKey();
  
  if (lenyomottGomb) {
    if (lenyomottGomb == '*') {
      beutottKod = "";
      alapAllapot();
    } 
    else if (lenyomottGomb == '#') {
      ellenorzes();
    }
    else {
      beutottKod += lenyomottGomb;
      lcd.setCursor(0, 1);
      String csillagok = "";
      for(int i = 0; i < beutottKod.length(); i++) {
        csillagok += "*";
      }
      lcd.print(csillagok);
    
      tone(hangszoro, 2000, 50);
    }
  }
}

void alapAllapot() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kerem a kodot:");
  beutottKod = "";
}

void ellenorzes() {
  lcd.clear();
  lcd.setCursor(0, 0);
  
  if (beutottKod == helyesKod) {
    lcd.print("ENGEDELYEZVE");
    digitalWrite(zoldLED, HIGH);
    
    tone(hangszoro, 1000, 200); 
    delay(200);
    tone(hangszoro, 1500, 200); 
    
    kapuSzervo.write(90);
    delay(3000);
    
    kapuSzervo.write(0);
    digitalWrite(zoldLED, LOW);
  } else {
    lcd.print("MEGTAGADVA");
    digitalWrite(pirosLED, HIGH);
    
    tone(hangszoro, 300, 1000); 
    delay(1500);
    
    digitalWrite(pirosLED, LOW);
  }
  alapAllapot();
}