// AULA 09 - Coordenadas GPS | Arduino Mega 2560
// Instale TinyGPSPlus (Mikal Hart) no Gerenciador de Bibliotecas.
// GPS TX -> D19 (RX1); D18 (TX1) -> divisor de tensao -> GPS RX. GND comum.
// Confira tensao e niveis logicos. Mantenha os motores desligados.
#include <TinyGPS++.h>

TinyGPSPlus gps;
unsigned long ultimoAviso = 0;

void setup() {
  Serial.begin(9600);   // computador
  Serial1.begin(9600);  // GPS (configuracao padrao)
  Serial.println("Aguardando sinal GPS...");
}

void loop() {
  // Recebe continuamente os caracteres NMEA.
  while (Serial1.available() > 0) {
    char caractere = Serial1.read();
    gps.encode(caractere);

    // Exibe somente uma localizacao nova e valida.
    if (gps.location.isUpdated() && gps.location.isValid()) {
      Serial.print("Latitude: ");
      Serial.println(gps.location.lat(), 6);
      Serial.print("Longitude: ");
      Serial.println(gps.location.lng(), 6);
      Serial.println();
    }
  }

  // A cada 5 segundos, informa falta de dados ou de posicao recente.
  if (millis() - ultimoAviso >= 5000UL) {
    ultimoAviso = millis();
    if (gps.charsProcessed() == 0) {
      Serial.println("Sem dados: confira TX, RX1 e alimentacao.");
    } else if (!gps.location.isValid() || gps.location.age() > 5000UL) {
      Serial.println("Sem posicao recente: aguarde em ceu aberto.");
    }
  }
}
