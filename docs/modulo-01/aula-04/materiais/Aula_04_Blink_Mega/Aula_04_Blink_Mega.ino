// Aula 04 - Programacao basica
// D8 -> resistor de 330 ohms -> LED -> GND
const int pinoLED = 8;
unsigned long tempoLigado = 1000;
unsigned long tempoDesligado = 1000;

void setup() {
  pinMode(pinoLED, OUTPUT); // Configura a saida
}

void loop() {
  digitalWrite(pinoLED, HIGH); // Liga
  delay(tempoLigado);          // Espera
  digitalWrite(pinoLED, LOW);  // Desliga
  delay(tempoDesligado);       // Espera
}
