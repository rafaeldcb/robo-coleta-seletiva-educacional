// AULA 06 - Primeiro movimento do robo 4WD
// Arduino Mega 2560 e dois drivers HW-354 (MX1508).
// Conjunto de bateria: 2 celulas de 3,7 V em serie (7,4 V nominal).
// GND comum entre o Mega, os drivers e o conjunto de bateria.
// Teste com rodas suspensas. Retire o LED de D8.
// Confira corrente dos motores, drivers, protoboards e fios.
// Confira a polaridade dos motores com a alimentacao desligada.
// O teste executa UMA vez ao ligar ou reiniciar a placa.

const int DE1 = 12;
const int DE2 = 11;
const int M_DD1 = 10;
const int M_DD2 = 9;
const int TE1 = 8;
const int TE2 = 7;
const int TD1 = 6;
const int TD2 = 5;

const int tempoMovimento = 700; // milissegundos
const int tempoPausa = 1000;

void setup() {
  // Configura cada pino como saida.
  pinMode(DE1, OUTPUT);
  pinMode(DE2, OUTPUT);
  pinMode(M_DD1, OUTPUT);
  pinMode(M_DD2, OUTPUT);
  pinMode(TE1, OUTPUT);
  pinMode(TE2, OUTPUT);
  pinMode(TD1, OUTPUT);
  pinMode(TD2, OUTPUT);

  // Comeca parado.
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, LOW);
  delay(2000);

  // Avanço
  digitalWrite(DE1, HIGH);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, HIGH);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, HIGH);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, HIGH);
  digitalWrite(TD2, LOW);
  delay(tempoMovimento);

  // Para antes de mudar de sentido.
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, LOW);
  delay(tempoPausa);

  // Recuo
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, HIGH);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, HIGH);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, HIGH);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, HIGH);
  delay(tempoMovimento);

  // Para antes de mudar de sentido.
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, LOW);
  delay(tempoPausa);

  // Giro à esquerda
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, HIGH);
  digitalWrite(M_DD1, HIGH);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, HIGH);
  digitalWrite(TD1, HIGH);
  digitalWrite(TD2, LOW);
  delay(tempoMovimento);

  // Para antes de mudar de sentido.
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, LOW);
  delay(tempoPausa);

  // Giro à direita
  digitalWrite(DE1, HIGH);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, HIGH);
  digitalWrite(TE1, HIGH);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, HIGH);
  delay(tempoMovimento);

  // Para antes de mudar de sentido.
  digitalWrite(DE1, LOW);
  digitalWrite(DE2, LOW);
  digitalWrite(M_DD1, LOW);
  digitalWrite(M_DD2, LOW);
  digitalWrite(TE1, LOW);
  digitalWrite(TE2, LOW);
  digitalWrite(TD1, LOW);
  digitalWrite(TD2, LOW);
  delay(tempoPausa);
}

void loop() {
  // Vazio: o teste nao se repete automaticamente.
}
