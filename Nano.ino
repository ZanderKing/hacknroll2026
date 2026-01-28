#include <LiquidCrystal.h> 
#include <Keypad.h>
#include <SoftwareSerial.h> // Necessary for D12 transmission

LiquidCrystal lcd(8, 9, 4, 5, 6, 7); 

// RX on D11 (unused), TX on D12
SoftwareSerial espSerial(11, 12); 

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2, 3, 10, 11}; 
byte colPins[COLS] = {A0, A1, A2, A3}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() { 
  // Hardware Serial for your PC (Serial Monitor)
  Serial.begin(9600); 
  // Software Serial for the ESP8266
  espSerial.begin(9600); 
  
  lcd.begin(16, 2); 
  lcd.print("System Ready");
}

void loop() { 
  char key = keypad.getKey(); 
  if (key) {
    lcd.clear();
    lcd.print("Key: ");
    lcd.print(key);
    
    // Send to ESP8266 via D12
    espSerial.print(key); 
    
    // Also print to your PC for confirmation
    Serial.print("Sent to ESP: ");
    Serial.println(key);
    
    delay(200); 
  }
}