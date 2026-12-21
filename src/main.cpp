#include <Arduino.h>

const int ledsAmount = 3;
const int leds[ledsAmount] = {7, 8, 9};
const int buttons[ledsAmount] = {5, 4, 3};

const int maxRounds = 3;
const int ledDelay = 1;
const int buzzer = 10;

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

int GetAnswer() {
  int resposta = 0;
  while (resposta < 1) {
    for (int i=0; i < ledsAmount; i++) {
      int pin = buttons[i];

      if (digitalRead(pin) == LOW) {
        while (digitalRead(pin) == LOW) {}
        resposta = leds[i];
      }
    }
  }

  return resposta;
}

void setup() {
  Serial.begin(9600);
  randomSeed(millis());

  pinMode(buzzer, OUTPUT);
  for (int i = 0; i < ledsAmount; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  Sound::Beep(1500);
  delay(250);

  for (int round = 1; round <= maxRounds + 1; round++) {
    int ledSequence[ledsAmount] = {};
    bool exit = false;

    for (int i = 0; i < round; i++) {
      int led = random(1, 4);
      int pin = leds[led - 1];
      ledSequence[i] = pin;

      digitalWrite(pin, HIGH);
      delay(ledDelay * 1000);
      digitalWrite(pin, LOW);
      delay(ledDelay * 1000);
    }

    Sound::Ready();
    for (int i=0; i < round; i++) {
      if (GetAnswer() != ledSequence[i]) {
        exit = true;
      }
      
      Sound::Beep(250);
    }
    
    if (exit) {
      Sound::Wrong();
      break;
    }

    Sound::Correct();
    delay(3000);
  }
}