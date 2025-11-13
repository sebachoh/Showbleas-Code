#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// Sensor de distancia
int TRIG = 10;
int ECO = 11;
int DURACION;
int DISTANCIA;



// Sensor de temperatura y presiòn
int SENSOR1;
int SENSOR2;
float TEMPERATURA;
float PRESION;
float SUMA1;
float SUMA2;


void setup() { 
  lcd.begin(16, 2);

  pinMode(10, OUTPUT);
  pinMode(11, INPUT);

  pinMode(8, INPUT);
  pinMode(9, INPUT);
  pinMode(1, OUTPUT);

}

void loop() {

  int boton1 = digitalRead(8);
  int boton2 = digitalRead(9);
  
  if (boton1 == HIGH){
    digitalWrite(1, HIGH);
  }
  if (boton2 == HIGH){
    digitalWrite(1, LOW);
  }


  SUMA1 = 0;
  for (int i=0; i<5; i++){
     SENSOR1 = analogRead(A0);
     TEMPERATURA = ((SENSOR1 * 5000.0) / 1023) / 10;
     SUMA1 = TEMPERATURA + SUMA1;
     delay(10);
  }
     
  SUMA2= 0;
  for (int j=0; j<5; j++){
     SENSOR2 = analogRead(A1);
     PRESION = SENSOR2;
     SUMA2 = PRESION + SUMA2;
     delay(10);
     
  }



  digitalWrite(10, HIGH);
  delay(1);
  digitalWrite(10, LOW);
  DURACION = pulseIn(11, HIGH);
  DISTANCIA = DURACION / 58.2;
  delay(10);

  

  
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(SUMA1/5.0,1);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print((SUMA2/35)-20);
  lcd.print("KPa");

  lcd.setCursor(10, 0);
  lcd.print("D:");
  lcd.print(DISTANCIA+1);
  lcd.print("cm");

  
}
