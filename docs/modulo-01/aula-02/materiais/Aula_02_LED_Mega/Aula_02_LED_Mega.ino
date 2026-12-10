// Aula 02 - Conhecendo o Arduino Mega 2560
// LED externo: D8 -> resistor de 330 ohms -> anodo do LED;
// catodo do LED -> GND. Montar com a placa desligada.
const int pinoLED = 8;

void setup() {
  pinMode(pinoLED, OUTPUT); // Configura a saida digital
}

void loop() {
  digitalWrite(pinoLED, HIGH); // Liga o LED
  delay(1000); // Espera 1 segundo
  digitalWrite(pinoLED, LOW); // Desliga o LED
  delay(1000); // Espera 1 segundo
}
