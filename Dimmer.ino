#include <RBDdimmer.h>

#include <LiquidCrystal.h>


// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
//const int rs = 12, en = 11, d4 = 8, d5 = 7, d6 = 6, d7 = 5;       // ARDUINO UNO
//const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;         // ARDUINO NANO
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 6;         // ARDUINO NANO
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

#define outputPin  13 
#define zerocross  2 // for boards with CHANGEBLE input pins
#define TempsMax 25

//dimmerLamp dimmer(outputPin, zerocross); //initialase port for dimmer for ESP8266, ESP32, Arduino due boards
dimmerLamp dimmer(outputPin); //initialase port for dimmer for MEGA, Leonardo, UNO, Arduino M0, Arduino Zero

void setup()  
{  
  Serial.begin(9600);
  while (!Serial);  // For Yun/Leo/Micro/Zero/...
  delay(100);
  Serial.println("\n\nToggle Dimmer test");
  
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  // Turn off the display:
  lcd.noDisplay();
  
  lcd.display();

  // Print a message to the LCD.
  lcd.setCursor(0, 0);
  lcd.print("Toggle Dimmer");

  dimmer.begin(NORMAL_MODE, ON); //dimmer initialisation: name.begin(MODE, STATE)
}

int Easing(int i)
{
  // (p) puissance 4
  //return (((float)i/100)*((float)i/100)*((float)i/100)*((float)i/100))*TempsMax;

  // (p) puissance 3
  return (((float)i/100)*((float)i/100)*((float)i/100))*TempsMax;
}

void allumeLED()
{
  int j=20;

  lcd.setCursor(0, 1);
  lcd.print("                ");  
  
  lcd.setCursor(0, 1);
  lcd.print("ON  :");   
  
  for (int i=0;i<=100;i++)
  {
    Serial.print(i);
    Serial.print(F(" "));
    
    Serial.println(i); 
    dimmer.setPower(i); // name.setPower(0%-100%)
    
    lcd.setCursor(5, 1);
    lcd.print("   ");  
  
    lcd.setCursor(5, 1);
    lcd.print(i);  
  
    lcd.setCursor(9, 1);
    lcd.print("%");  
  
    Serial.println(Easing(i));    
    j=Easing(i);

    delay(j);
  }
}

void eteintLED()
{
  int j=20;
  
  lcd.setCursor(0, 1);
  lcd.print("                ");  
  
  lcd.setCursor(0, 1);
  lcd.print("OFF :");   
  
  
  for (int i=100;i>=0;i--)
  {
    Serial.print(i);
    Serial.print(F(" "));
    
    Serial.println(i); 
    dimmer.setPower(i); // name.setPower(0%-100%)
    
    lcd.setCursor(5, 1);
    lcd.print("   ");  
  
    lcd.setCursor(5, 1);
    lcd.print(i);  
  
    lcd.setCursor(9, 1);
    lcd.print("%");  
  
    Serial.println(Easing(i));    
    j=Easing(i);   
    
    delay(j);
  }
}


void loop()                     // run over and over again
{
  allumeLED();
  delay(2000);
  eteintLED();
  delay(2000);
}
