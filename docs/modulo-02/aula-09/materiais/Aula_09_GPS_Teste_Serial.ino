// AULA 09 - Teste da comunicacao GPS | Arduino Mega 2560
// GPS TX -> D19 (RX1); D18 (TX1) -> divisor de tensao -> GPS RX. GND comum.
// Confira a alimentacao e os niveis logicos da placa antes de ligar.
void setup() {
  Serial.begin(9600);   // Monitor Serial do computador
  Serial1.begin(9600);  // GPS: velocidade padrao NEO-6M
}

void loop() {
  // Enquanto houver caracteres do GPS, envie-os ao computador.
  while (Serial1.available() > 0) {
    char caractere = Serial1.read();
    Serial.print(caractere);
  }
}
