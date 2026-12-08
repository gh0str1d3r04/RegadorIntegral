#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int pinHumedad = A0; 
const int pinRele = 2;     
const int valorSecoAire = 360;  
const int valorHumedoAgua = 180; 
const int umbralActivarRiego = 300; 

void setup() {
  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  
  pinMode(pinRele, OUTPUT);
  digitalWrite(pinRele, LOW); //Apagado al inicio el relé apagado por que inciaría regando

  lcd.setCursor(0, 0);
  lcd.print("Sistema Riego");
  lcd.setCursor(0, 1);
  delay(1500);
  lcd.clear();
}
void loop() {
  int lecturaRaw = analogRead(pinHumedad);
  Serial.print("Lectura RAW: ");
  Serial.print(lecturaRaw);

  int porcentajeHumedad = map(lecturaRaw, valorSecoAire, valorHumedoAgua, 0, 100);

  porcentajeHumedad = constrain(porcentajeHumedad, 0, 100);

  lcd.setCursor(0, 0);
  lcd.print("Humedad: ");
  lcd.print(porcentajeHumedad);
  lcd.print("%   "); 

  lcd.setCursor(0, 1);
  if (lecturaRaw >= umbralActivarRiego) {
    digitalWrite(pinRele, HIGH); 
    lcd.print("Regando ");
  } else {
    digitalWrite(pinRele, LOW);  
    lcd.print("Regado ");
  }
  delay(800);
}
