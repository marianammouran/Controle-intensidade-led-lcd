/*#include <Arduino.h>
#define pinBotao 18
#define pinLed 22

bool estadoAnteriorBotao = 0;
bool estadoBotao = 0;
bool estadoLed = 0;


void setup() {
  Serial.begin(9600);
 pinMode(pinLed, OUTPUT); 
 pinMode(pinBotao, INPUT_PULLUP);
}

void loop() 
{
   estadoBotao = digitalRead(pinBotao);

if (estadoAnteriorBotao == 1 && estadoBotao == 0 ) {
  estadoLed = !estadoLed;

}
  if(estadoAnteriorBotao == 0 && estadoBotao == 1 ) 
  
  if(estadoLed == 1) {
      digitalWrite (pinLed,HIGH);
  }else {
      digitalWrite (pinLed, LOW);
      
    }
  
 estadoAnteriorBotao = estadoBotao;
 
}
*/
/*
#include <Arduino.h>
#include <Bounce2.h>

#define BOTAO 18

Bounce btn = Bounce();  
int contador = 0;

void setup() {
  Serial.begin(9600);
  pinMode(BOTAO, INPUT_PULLUP);

  btn.attach(BOTAO); 

  Serial.println("Contagem com Bounce2 e delay iniciada...");
}

void loop() {
  btn.update();  

  if (btn.fell()) {  
    contador++;
    Serial.print("Contagem: ");
    Serial.println(contador);
    delay(200); 
  }
}
*/




  #include <Arduino.h>
#include <Bounce2.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LED 23
#define BTN_AUMENTAR 18
#define BTN_DIMINUIR 19

int brilho = 0; 

Bounce btnMais = Bounce();
Bounce btnMenos = Bounce();

LiquidCrystal_I2C lcd(0x27, 20, 4); 

void atualizarLCD() {
  lcd.setCursor(0, 0);
  lcd.print("Controle de Brilho   ");
  lcd.setCursor(0, 1);
  lcd.print("Brilho: ");
  lcd.print(map(brilho, 0, 255, 0, 100));
  lcd.print("%   ");
}

void setup() {
  Serial.begin(9600);

  pinMode(LED, OUTPUT);
  pinMode(BTN_AUMENTAR, INPUT_PULLUP);
  pinMode(BTN_DIMINUIR, INPUT_PULLUP);

  btnMais.attach(BTN_AUMENTAR);
  btnMenos.attach(BTN_DIMINUIR);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  atualizarLCD();

  Serial.println("Sistema iniciado!");
}

void loop() {
  btnMais.update();
  btnMenos.update();

  
  if (btnMais.fell()) {
    brilho += 25;
    if (brilho > 255) brilho = 255;

    Serial.print("Brilho: ");
    Serial.print(map(brilho, 0, 255, 0, 100));
    Serial.println("%");

    atualizarLCD();
    delay(150);
  }

 
  if (btnMenos.fell()) {
    brilho -= 25;
    if (brilho < 0) brilho = 0;

    Serial.print("Brilho: ");
    Serial.print(map(brilho, 0, 255, 0, 100));
    Serial.println("%");

    atualizarLCD();
    delay(100);
  }

 
  int tempoLigado = map(brilho, 0, 255, 0, 100);   
  int tempoDesligado = 100 - tempoLigado;          

  digitalWrite(LED, HIGH);
  delay(tempoLigado);
  digitalWrite(LED, LOW);
  delay(tempoDesligado);
}
