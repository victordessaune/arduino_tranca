
#include <Password.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>

Password password = Password( "123" );

const byte ROWS = 4; 
const byte COLS = 3; 

char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte rowPins[ROWS] = { 4,5,6,7 };
byte colPins[COLS] = { 8,9,10 };


Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );

LiquidCrystal_I2C lcd(41, 16, 2);

void setup(){

  delay(500);

  lcd.init();
  lcd.backlight();
  keypad.addEventListener(keypadEvent);

  lcd.setCursor(0, 0);
  lcd.print("TESTE");

}

void loop(){
  keypad.getKey();
}

void keypadEvent(KeypadEvent eKey){
  switch (keypad.getState()){
    case PRESSED:
	switch (eKey){
	  case '*': checkPassword(); break;
	  case '#': password.reset(); break;
	  default: password.append(eKey);
     }
  }
}

void checkPassword(){
  if (password.evaluate()){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Acesso autorizado");
    digitalWrite(13, HIGH);
    delay(1000);
    digitalWrite(13, LOW);
  }else{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Acesso não autorizado");
  }
}