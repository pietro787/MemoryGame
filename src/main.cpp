#include <Arduino.h>

const int ledsAmount = 2;
const int leds[ledsAmount] = {8, 9};
const int buttons[ledsAmount] = {2, 3};

const int ledDelay = 1;
const int buzzer = 13;
int maxRounds = 3;

namespace Sound {
  void Beep(int duration = 500) {
    digitalWrite(buzzer, HIGH);
    delay(duration);
    digitalWrite(buzzer, LOW);
  }
  
  void Wrong() {
    Beep(1500);
  }

  void Correct() {
    for (int i=0; i < 2; i++) {
      Beep(500);
      delay(500);
    }
  }

  void Ready() {
    Correct();
    Beep(1500);
  }
}

void mostrarArray(const int v[], int tamanho) {
  Serial.print("[");
  for (int i = 0; i < tamanho; i++) {
    Serial.print(v[i]);
    if (i < tamanho - 1) {
      Serial.print(", ");
    }
  }
  Serial.println("]");
}

int GetAnswer() {
  int resposta = 0;
  int buttonPin = 0;

  Serial.println("esperando resposta...");
  while (resposta < 1) {
    for (int i=0; i < ledsAmount; i++) {
      int pin = buttons[i];

      if (digitalRead(pin) == LOW) {
        Serial.println("clickou!");
        while (digitalRead(pin) == LOW) {Serial.println("esperando soltar...");}
        
        Serial.println("soltou");
        buttonPin = buttons[i];
        resposta = leds[i];
        break;
      }
    }
  }

  Serial.println("----------------------------------");
  Serial.print("resposta (led pin):");
  Serial.println(resposta);

  Serial.print("resposta (button pin):");
  Serial.println(buttonPin);
  Serial.println("----------------------------------");

  return resposta;
}

void setup() {
  Serial.begin(9600);
  Serial.println("-------------- SETUP -------------");

  pinMode(buzzer, OUTPUT);
  for (int i = 0; i < ledsAmount; i++) {
    pinMode(leds[i], OUTPUT);
    pinMode(buttons[i], INPUT_PULLUP);

    Serial.print("led setup: ");
    Serial.println(leds[i]);
    
    Serial.print("button setup: ");
    Serial.println(buttons[i]);
    Serial.println("---------------------");
  }

  Serial.println("\n\n");
  if (maxRounds > ledsAmount) {
    maxRounds = ledsAmount;
  }
}

void loop() {
  Sound::Beep(1500);
  delay(1000);

  randomSeed(millis());
  Serial.println("---------- NOVA PARTIDA ----------");
  for (int round = 1; round <= maxRounds; round++) {
    Serial.print("round: ");
    Serial.println(round);
    delay(1000);

    int ledSequence[round] = {};
    bool exit = false;

    for (int i = 0; i < round; i++) {
      int led = random(1, ledsAmount + 1);
      int pin = leds[led - 1];
      ledSequence[i] = pin;

      Serial.print("[CHEAT] Led pin:");
      Serial.println(pin);

      Serial.print("[CHEAT] Button pin:");
      Serial.println(buttons[i - 1]);

      Serial.print("[CHEAT] Sequence:");
      mostrarArray(ledSequence, sizeof(ledSequence) / sizeof(ledSequence[0]));
      if (round > 1 && i + 1 < round) {
        Serial.println("----------------------------------");
      }

      digitalWrite(pin, HIGH);
      delay(ledDelay * 1000);
      digitalWrite(pin, LOW);
      delay(ledDelay * 1000);
    }

    Sound::Ready();
    for (int i=0; i < round; i++) {
      if (GetAnswer() != ledSequence[i]) {
        Serial.println("errou");
        exit = true;
        break;
      }
      
      Sound::Beep(250);
    }
    
    if (exit) {
      Sound::Wrong();
      break;
    }

    if (round == maxRounds) {
      Serial.println("VOCÊ GANHOU!");
    }

    Sound::Correct();
    delay(3000);
  }

  Serial.println("        - FIM DA PARTIDA -\n\n");
}