// TESTE 6: DIAGNÓSTICO AUTOMÁTICO DA PROTOBOARD (ESP32-C3 SuperMini)
// Funciona com as duas montagens: a do nosso mapa (firmware e placa de circuito) e a do mapa
// do outro chat. O próprio teste descobre onde estão o AHT20 e o buzzer e diz qual fio está errado.
// Não pergunta nada: é só olhar e escutar, e depois copiar o Monitor Serial e mandar.
//
//  Montagem certa (firmware e placa):  SDA = GPIO6, SCL = GPIO7, buzzer = GPIO10,
//                                      vermelho = GPIO3, verde = GPIO4, botão = GPIO1, PIR = GPIO0
//  Mapa do outro chat:                 SDA = GPIO5, SCL = GPIO6, buzzer = GPIO7, azul = GPIO10
//
// Arduino IDE: placa "ESP32C3 Dev Module", USB CDC On Boot: Enabled, Flash Mode: DIO, Monitor em 115200.

#include <Wire.h>

#define LED_R    3
#define LED_G    4
#define BOTAO    1
#define PIR      0
#define LED_ESP  8     // LED azul da placa do ESP, acende com LOW

void cabecalho(const char* t) { Serial.printf("\n---------- %s ----------\n", t); }

bool achaAht(int sda, int scl) {
  Wire.end();
  Wire.begin(sda, scl);
  delay(50);
  Wire.beginTransmission(0x38);
  bool ok = Wire.endTransmission() == 0;
  Serial.printf("   SDA=GPIO%d  SCL=GPIO%d : %s\n", sda, scl, ok ? "AHT20 ENCONTRADO" : "nada");
  return ok;
}

bool lerAht(float &t, float &u) {
  Wire.beginTransmission(0x38);
  Wire.write(0xAC); Wire.write(0x33); Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  delay(85);
  if (Wire.requestFrom(0x38, 6) != 6) return false;
  uint8_t d[6];
  for (int i = 0; i < 6; i++) d[i] = Wire.read();
  uint32_t h = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
  uint32_t tt = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];
  u = h * 100.0 / 1048576.0;
  t = tt * 200.0 / 1048576.0 - 50.0;
  return true;
}

void pulsa(int pino, const char* oque, int vezes) {
  pinMode(pino, OUTPUT);
  Serial.printf("   GPIO%-2d -> %s\n", pino, oque);
  for (int i = 0; i < vezes; i++) {
    digitalWrite(pino, HIGH); delay(400);
    digitalWrite(pino, LOW);  delay(400);
  }
  delay(800);
}

void setup() {
  pinMode(LED_ESP, OUTPUT); digitalWrite(LED_ESP, LOW);   // LED azul da placa aceso = programa rodando
  pinMode(10, OUTPUT); digitalWrite(10, LOW);
  pinMode(LED_R, OUTPUT);  digitalWrite(LED_R, LOW);
  pinMode(LED_G, OUTPUT);  digitalWrite(LED_G, LOW);
  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(PIR, INPUT);
  Serial.begin(115200);
  delay(2500);
  Serial.println("\n\n===== TESTE 6: DIAGNOSTICO AUTOMATICO =====");

  // 1) AHT20: procura nas duas montagens
  cabecalho("1) AHT20");
  bool certo  = achaAht(6, 7);
  bool outro  = !certo && achaAht(5, 6);
  if (certo) {
    float t, u;
    if (lerAht(t, u)) Serial.printf("   leitura: %.1f C  %.1f %%\n", t, u);
    Serial.println("   OK: o AHT esta nos pinos certos.");
  } else if (outro) {
    Serial.println("   O AHT esta na montagem do outro chat. Mude o fio do SDA para o GPIO6 e o do SCL para o GPIO7.");
  } else {
    Serial.println("   AHT20 nao respondeu. Confira: VCC no trilho de 3V3 (nao no 5V), GND, SDA no GPIO6, SCL no GPIO7");
    Serial.println("   e se o SDA e o SCL nao estao trocados.");
  }
  Wire.end();

  // 2) saídas: olhe e escute
  cabecalho("2) LED e buzzer: olhe e escute");
  Serial.println("   Cada pino vai piscar/apitar 3 vezes. Anote o que aconteceu em cada linha.");
  delay(1500);
  pulsa(LED_R, "deve piscar o VERMELHO", 3);
  pulsa(LED_G, "deve piscar o VERDE", 3);
  pulsa(10,    "deve APITAR o buzzer (montagem certa). Se piscou o AZUL, e a montagem do outro chat", 3);
  pulsa(7,     "nao deve acontecer nada. Se APITOU, o buzzer esta no GPIO7: mude para o GPIO10", 3);
  pinMode(7, INPUT);

  // 3) botão: confere curto com o GND
  cabecalho("3) Botao (GPIO1)");
  int zeros = 0;
  for (int i = 0; i < 20; i++) { if (digitalRead(BOTAO) == LOW) zeros++; delay(10); }
  if (zeros == 20) {
    Serial.println("   NAO aperte agora... o pino ja esta em 0 com o botao solto: esta em CURTO com o GND.");
    Serial.println("   O fio do GND esta na perna ligada a do GPIO1. Passe o fio do GND para a perna da DIAGONAL.");
  } else {
    Serial.println("   Solto = 1, certo. Aperte o botao algumas vezes nos proximos 10 s.");
    int apertos = 0; bool ant = HIGH; unsigned long t0 = millis();
    while (millis() - t0 < 10000) {
      bool ag = digitalRead(BOTAO);
      if (ant == HIGH && ag == LOW) { apertos++; Serial.printf("   apertou (%d)\n", apertos); }
      ant = ag; delay(30);
    }
    Serial.println(apertos ? "   OK." : "   Nenhum aperto: o fio do GND nao chega na outra perna do botao.");
  }

  // 4) PIR
  cabecalho("4) PIR (GPIO0)");
  Serial.println("   Fique parado longe dele por 1 min (aquecimento) e depois passe a mao na frente.");
  Serial.println("   O vermelho acende quando ele detecta. Abaixo, o estado a cada segundo.");
}

void loop() {
  static unsigned long t = 0;
  static int mudancas = 0;
  static bool ant = LOW;
  bool p = digitalRead(PIR);
  digitalWrite(LED_R, p);
  if (p != ant) { mudancas++; ant = p; }
  if (millis() - t >= 1000) {
    t = millis();
    Serial.printf("   %3lu s  pir=%d  botao=%d  (mudancas do pir: %d)\n", millis() / 1000, p, digitalRead(BOTAO), mudancas);
  }
  delay(20);
}
