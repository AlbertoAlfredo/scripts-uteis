#include <Arduino.h>
#include <BleKeyboard.h>

const int QUANTIDADE_BOTOES = 10;

int pinos[QUANTIDADE_BOTOES] = {4, 13, 14, 27, 12, 34, 33, 32, 18, 19};

// Exemplo: cada botão envia Ctrl + Shift + (F1 a F10)
// uint8_t teclasAlvo[QUANTIDADE_BOTOES] = {
//   KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5,
//   KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10
// };

uint8_t teclasAlvo[QUANTIDADE_BOTOES] = {
  KEY_F24, KEY_F23, KEY_F22, KEY_F21, KEY_F20,
  KEY_F19, KEY_F18, KEY_F17, KEY_F16, KEY_F15
};



int ultimoEstado[QUANTIDADE_BOTOES] = {
  HIGH, HIGH, HIGH, HIGH, HIGH,
  HIGH, HIGH, HIGH, HIGH, HIGH
};

bool jaEstavaConectado = false;

BleKeyboard bleKeyboard("Stream Deck do Alberto", "Feito na Gambiarra", 100);

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("Iniciando Stream Deck...");

  for (int i = 0; i < QUANTIDADE_BOTOES; i++) {
    pinMode(pinos[i], INPUT_PULLUP);
  }

  bleKeyboard.begin();
  Serial.println("Bluetooth iniciado. Aguardando conexao...");
}

void loop() {
  bool estaConectado = bleKeyboard.isConnected();

  if (estaConectado && !jaEstavaConectado) {
    Serial.println("BLE conectado!");
    jaEstavaConectado = true;
  }

  if (!estaConectado && jaEstavaConectado) {
    Serial.println("BLE desconectado!");
    jaEstavaConectado = false;
  }

  for (int i = 0; i < QUANTIDADE_BOTOES; i++) {
    int pinoAtual = pinos[i];
    uint8_t teclaAtual = teclasAlvo[i];
    int estadoAtual = digitalRead(pinoAtual);

    if (estadoAtual != ultimoEstado[i]) {
      delay(25);
      estadoAtual = digitalRead(pinoAtual);

      if (estadoAtual != ultimoEstado[i]) {
        if (estadoAtual == LOW) {
          Serial.print("Pressionou pino ");
          Serial.println(pinoAtual);

          if (estaConectado) {
            // bleKeyboard.press(KEY_LEFT_CTRL);
            // bleKeyboard.press(KEY_LEFT_SHIFT);
            // bleKeyboard.press(KEY_LEFT_ALT);
            bleKeyboard.press(teclaAtual);
            Serial.println("Enviou Ctrl + Shift + tecla");
          } else {
            Serial.println("Nao enviou: BLE nao conectado");
          }
        }

        if (estadoAtual == HIGH) {
          Serial.print("Soltou pino ");
          Serial.println(pinoAtual);

          if (estaConectado) {
            bleKeyboard.releaseAll();
            Serial.println("Liberou teclas (releaseAll)");
          }
        }

        ultimoEstado[i] = estadoAtual;
      }
    }
  }
}
