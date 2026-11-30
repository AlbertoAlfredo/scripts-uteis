#include <Arduino.h>
#include <BleKeyboard.h>

// Pinos recomendados com INPUT_PULLUP e sem interferir no boot
const int numBotoes = 10;
const int pinosBotoes[] = {4, 13, 14, 16, 17, 18, 19, 21, 22, 23};
const uint8_t teclas[] = {
  KEY_F13, KEY_F14, KEY_F15, KEY_F16, KEY_F17,
  KEY_F18, KEY_F19, KEY_F20, KEY_F21, KEY_F22
};
int estadoAnterior[] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

// Instância global para ser acessada no setup() e no loop()
BleKeyboard bleKeyboard("Stream Deck do Alberto", "Feito na Gambiarra", 100);

void setup() {
  for (int i = 0; i < numBotoes; i++) {
    pinMode(pinosBotoes[i], INPUT_PULLUP);
  }

  bleKeyboard.begin();
}

void loop() {
  if (bleKeyboard.isConnected()) {
    for (int i = 0; i < numBotoes; i++) {
      int estadoAtual = digitalRead(pinosBotoes[i]);

      if (estadoAtual != estadoAnterior[i]) {
        if (estadoAtual == LOW) {
          bleKeyboard.press(teclas[i]);
        } else {
          bleKeyboard.release(teclas[i]);
        }
        estadoAnterior[i] = estadoAtual;
      }
    }
  }

  // Pequeno debounce geral para estabilizar leitura dos botões
  delay(15);
}