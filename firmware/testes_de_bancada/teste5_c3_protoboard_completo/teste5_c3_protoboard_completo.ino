// TESTE DA PROTOBOARD DEFINITIVA, COMPLETO (ESP32-C3 SuperMini + AHT20)
// Testa o AHT20, o LED RGB, o buzzer (pelo BC337), o botão e o PIR, nessa ordem.
// Não precisa instalar biblioteca: o AHT20 é lido direto pelo I2C (Wire).
//
// LIGAÇÃO (igual ao mapa "Protoboard da Caixa Definitiva")
//   GPIO3  -> R1 220 Ω -> LED vermelho
//   GPIO4  -> R2 47 Ω  -> LED verde        (catodo K do LED no GND)
//   GPIO10 -> R4 1 kΩ  -> base do BC337    (buzzer entre 5V e o coletor; diodo ainda fora)
//   GPIO1  -> botão -> GND                 (pull-up interno)
//   GPIO0  -> OUT do PIR AM312             (VCC no 3V3, GND no GND)
//   GPIO6  -> SDA do AHT20 (a3 -> a13)     GPIO7 -> SCL (a4 -> a15)
//   AHT20 em e12 e13 e14 e15 = VDD SDA GND SCL; a12 no 3V3, a14 no GND
//
// NA ARDUINO IDE
//   Ferramentas > Placa > esp32 > "ESP32C3 Dev Module" (ou "Nologo ESP32C3 Super Mini")
//   Ferramentas > USB CDC On Boot > "Enabled"   (sem isso o Monitor Serial fica vazio)
//   Monitor Serial em 115200.
//   Se a gravação não começar: segure o botão BOOT da placa, aperte e solte RESET, solte o BOOT
//   e grave de novo. Depois de gravar, aperte RESET.

#define PINO_LED_R   3
#define PINO_LED_G   4
#define PINO_BUZZER 10
#define PINO_BOTAO   1
#define PINO_PIR     0
#define PINO_SDA     6
#define PINO_SCL     7
#define AHT_END   0x38

#include <Wire.h>

const unsigned long AQUECIMENTO_PIR_MS = 60000;  // o PIR precisa de ~1 min parado depois de ligar
const unsigned long PRAZO_BOTAO_MS     = 20000;  // tempo para apertar o botão
const unsigned long PRAZO_PIR_MS       = 30000;  // tempo para o PIR ver movimento depois do aquecimento

bool okAht = false, okLed = false, okBuzzer = false, okBotao = false, okPir = false;
unsigned long inicio;

void led(bool r, bool g) {
  digitalWrite(PINO_LED_R, r);
  digitalWrite(PINO_LED_G, g);
}

void bip(int ms) {
  digitalWrite(PINO_BUZZER, HIGH);
  delay(ms);
  digitalWrite(PINO_BUZZER, LOW);
}

// espera o usuário digitar s/n no Monitor Serial (Enter); sem resposta em 15 s conta como "n"
bool perguntar(const char* pergunta) {
  Serial.printf("%s (digite s ou n e Enter): ", pergunta);
  while (Serial.available()) Serial.read();
  unsigned long t = millis();
  while (millis() - t < 15000) {
    if (Serial.available()) {
      char c = Serial.read();
      if (c == 's' || c == 'S') { Serial.println("s"); return true; }
      if (c == 'n' || c == 'N') { Serial.println("n"); return false; }
    }
    delay(10);
  }
  Serial.println("(sem resposta)");
  return false;
}

// ---------- AHT20 (sem biblioteca) ----------
bool ahtLer(float &temp, float &umid) {
  Wire.beginTransmission(AHT_END);
  Wire.write(0xAC); Wire.write(0x33); Wire.write(0x00);   // pede uma medida
  if (Wire.endTransmission() != 0) return false;
  delay(85);
  if (Wire.requestFrom(AHT_END, 6) != 6) return false;
  uint8_t d[6];
  for (int i = 0; i < 6; i++) d[i] = Wire.read();
  if (d[0] & 0x80) return false;                           // ainda medindo
  uint32_t h = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
  uint32_t t = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];
  umid = h * 100.0 / 1048576.0;
  temp = t * 200.0 / 1048576.0 - 50.0;
  return true;
}

void testeAht() {
  Serial.println("\n1) AHT20 (temperatura e umidade)");
  Wire.begin(PINO_SDA, PINO_SCL);
  Serial.print("   procurando no I2C:");
  int achados = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { Serial.printf(" 0x%02X", a); achados++; }
  }
  Serial.println(achados ? "" : " nada");
  Wire.beginTransmission(AHT_END);
  if (Wire.endTransmission() != 0) {
    Serial.println("   AHT20 nao respondeu em 0x38. Confira: a12 no 3V3, a14 no GND, a3->a13 (SDA), a4->a15 (SCL),");
    Serial.println("   a ordem VDD/SDA/GND/SCL impressa no modulo e as soldas dos pinos.");
    return;
  }
  // calibracao (so se o sensor pedir)
  Wire.requestFrom(AHT_END, 1);
  if (Wire.available() && !(Wire.read() & 0x08)) {
    Wire.beginTransmission(AHT_END); Wire.write(0xBE); Wire.write(0x08); Wire.write(0x00); Wire.endTransmission();
    delay(20);
  }
  float t, u, u0 = -1, uMax = 0;
  Serial.println("   5 leituras com o sensor parado:");
  for (int i = 0; i < 5; i++) {
    if (ahtLer(t, u)) { Serial.printf("   %.1f C   %.1f %%\n", t, u); if (u0 < 0) u0 = u; }
    else Serial.println("   leitura falhou");
    delay(1000);
  }
  if (u0 < 0) { Serial.println("   O sensor responde mas nao mede. Confira as soldas."); return; }
  bool faixa = t > 10 && t < 50 && u > 5 && u < 100;
  Serial.println("   Agora sopre ou bafeje de perto no sensor (10 s): a umidade tem que subir.");
  unsigned long t0 = millis();
  while (millis() - t0 < 10000) {
    if (ahtLer(t, u)) { Serial.printf("   %.1f C   %.1f %%\n", t, u); if (u > uMax) uMax = u; }
    delay(1000);
  }
  bool reagiu = uMax - u0 >= 3;
  Serial.printf("   umidade subiu %.1f pontos\n", uMax - u0);
  okAht = faixa && reagiu;
  if (!faixa) Serial.println("   Valores fora do normal para um quarto. Confira as soldas.");
  else if (!reagiu) Serial.println("   Nao reagiu ao sopro. Tente bafejar mais perto e aperte RESET para repetir.");
  else Serial.println("   OK.");
}

void testeLed() {
  Serial.println("\n2) LED RGB");
  for (int i = 0; i < 3; i++) {
    Serial.println("   vermelho..."); led(1, 0); delay(1000);
    Serial.println("   verde...");    led(0, 1); delay(1000);
    Serial.println("   amarelo (os dois)..."); led(1, 1); delay(1000);
    led(0, 0); delay(400);
  }
  okLed = perguntar("   O LED acendeu vermelho, verde e amarelo?");
  if (!okLed) Serial.println("   Confira: perna K (a mais longa) no GND, R1 em i11-i14, R2 em j12-j16, fios h6->h11 e h5->h12.");
}

void testeBuzzer() {
  Serial.println("\n3) Buzzer");
  for (int i = 0; i < 3; i++) { bip(150); delay(250); }
  delay(300);
  bip(800);
  okBuzzer = perguntar("   Ouviu 3 bips curtos e 1 longo?");
  if (!okBuzzer) Serial.println("   Confira: BC337 em d20 d21 d22 (E B C, lado reto para a coluna a), a20 no GND, buzzer + em a27 e d27 no 5V, fio c22->d24.");
}

void testeBotao() {
  Serial.println("\n4) Botao: aperte o botao agora (20 s)");
  unsigned long t = millis();
  int apertos = 0;
  bool anterior = HIGH;
  while (millis() - t < PRAZO_BOTAO_MS && apertos < 3) {
    bool agora = digitalRead(PINO_BOTAO);
    if (anterior == HIGH && agora == LOW) {
      apertos++;
      Serial.printf("   apertou (%d de 3)\n", apertos);
      led(0, 1); bip(60);
    }
    if (agora == HIGH) led(0, 0);
    anterior = agora;
    delay(30);   // filtra o repique do contato
  }
  led(0, 0);
  okBotao = apertos > 0;
  if (apertos == 0) Serial.println("   Nenhum aperto. Confira: perna A em i8, a perna na diagonal no trilho - (GND).");
  else if (apertos < 3) Serial.println("   Funcionou (aperte 3 vezes da proxima vez para conferir melhor).");
  else Serial.println("   OK.");
}

void testePir() {
  Serial.println("\n5) PIR: fique parado longe do sensor durante o aquecimento");
  while (millis() - inicio < AQUECIMENTO_PIR_MS) {
    unsigned long falta = (AQUECIMENTO_PIR_MS - (millis() - inicio)) / 1000;
    Serial.printf("   aquecendo... %lu s\n", falta);
    delay(5000);
  }
  Serial.println("   Pronto. Passe a mao na frente do PIR (30 s).");
  unsigned long t = millis();
  int deteccoes = 0;
  bool anterior = digitalRead(PINO_PIR);
  while (millis() - t < PRAZO_PIR_MS && deteccoes < 2) {
    bool agora = digitalRead(PINO_PIR);
    led(agora, 0);
    if (!anterior && agora) { deteccoes++; Serial.printf("   movimento detectado (%d)\n", deteccoes); }
    if (anterior && !agora) Serial.println("   parou");
    anterior = agora;
    delay(50);
  }
  led(0, 0);
  okPir = deteccoes > 0;
  if (!okPir) Serial.println("   Nada detectado. Confira a ordem VCC/OUT/GND embaixo do PIR, i4->j22 (3V3), h9->h23 e j24 no GND.");
}

void setup() {
  // buzzer e LED desligados antes de tudo
  pinMode(PINO_BUZZER, OUTPUT); digitalWrite(PINO_BUZZER, LOW);
  pinMode(PINO_LED_R, OUTPUT);
  pinMode(PINO_LED_G, OUTPUT);
  led(0, 0);
  pinMode(PINO_BOTAO, INPUT_PULLUP);
  pinMode(PINO_PIR, INPUT);
  inicio = millis();

  Serial.begin(115200);
  delay(2500);   // tempo para o Monitor Serial conectar pela USB
  Serial.println("\n=== Teste da protoboard completa (ESP32-C3 + AHT20) ===");

  testeAht();
  testeLed();
  testeBuzzer();
  testeBotao();
  testePir();

  Serial.println("\n=== RESULTADO ===");
  Serial.printf("AHT20   : %s\n", okAht    ? "OK" : "FALHOU");
  Serial.printf("LED RGB : %s\n", okLed    ? "OK" : "FALHOU");
  Serial.printf("Buzzer  : %s\n", okBuzzer ? "OK" : "FALHOU");
  Serial.printf("Botao   : %s\n", okBotao  ? "OK" : "FALHOU");
  Serial.printf("PIR     : %s\n", okPir    ? "OK" : "FALHOU");
  Serial.println("\nModo livre: temperatura e umidade a cada 2 s; PIR acende o vermelho, botao acende o verde e bipa. Aperte RESET para repetir.");
}

void loop() {
  // modo livre, para ficar testando a vontade
  static bool botaoAnterior = HIGH;
  bool botao = digitalRead(PINO_BOTAO);
  bool pir = digitalRead(PINO_PIR);
  led(pir, botao == LOW);
  if (botaoAnterior == HIGH && botao == LOW) bip(80);
  botaoAnterior = botao;
  static unsigned long tl = 0;
  if (millis() - tl >= 2000) {
    tl = millis();
    float t, u;
    if (ahtLer(t, u)) Serial.printf("%.1f C   %.1f %%   pir=%d\n", t, u, pir);
    else Serial.println("AHT20 sem leitura");
  }
  delay(30);
}
