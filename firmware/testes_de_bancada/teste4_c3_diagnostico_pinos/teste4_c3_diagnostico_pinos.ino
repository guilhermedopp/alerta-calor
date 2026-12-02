// DIAGNÓSTICO DOS PINOS (ESP32-C3 SuperMini na protoboard)
// Não pergunta nada: fica rodando e mostrando tudo no Monitor Serial (115200).
//
//  - LED: acende o vermelho 2 s, apaga, acende o verde 2 s, apaga... sem parar.
//    O Monitor diz qual deveria estar aceso. Assim dá para medir com o multímetro com calma.
//  - Botão (GPIO1) e PIR (GPIO0): o estado aparece a cada meio segundo.
//      botao=1 solto / botao=0 apertado
//      pir=0 parado  / pir=1 movimento (só depois de ~1 min ligado)
//  - LED azul da própria placa (GPIO8) pisca junto: se ele pisca, o programa está rodando.
//
// Na Arduino IDE: placa "ESP32C3 Dev Module", USB CDC On Boot: Enabled, Flash Mode: DIO.

#define LED_R   3
#define LED_G   4
#define BOTAO   1
#define PIR     0
#define LED_ESP 8   // LED azul da placa, acende com LOW

void setup() {
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_ESP, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(PIR, INPUT);
  Serial.begin(115200);
  delay(2000);
  Serial.println("\n=== Diagnostico dos pinos ===");
}

void loop() {
  static unsigned long t0 = 0;
  static int fase = 0;               // 0 = vermelho, 1 = nada, 2 = verde, 3 = nada
  if (millis() - t0 >= 2000) {
    t0 = millis();
    fase = (fase + 1) % 4;
    digitalWrite(LED_R, fase == 0);
    digitalWrite(LED_G, fase == 2);
    const char* nome[] = {"VERMELHO aceso (GPIO3 = 3,3 V)", "tudo apagado", "VERDE aceso (GPIO4 = 3,3 V)", "tudo apagado"};
    Serial.printf("\nLED: %s\n", nome[fase]);
  }
  static unsigned long t1 = 0;
  if (millis() - t1 >= 500) {
    t1 = millis();
    digitalWrite(LED_ESP, !digitalRead(LED_ESP));
    Serial.printf("botao=%d  pir=%d\n", digitalRead(BOTAO), digitalRead(PIR));
  }
}
