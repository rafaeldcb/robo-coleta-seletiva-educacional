// AULA 08 - Desvio de obstaculos | Arduino Mega 2560
// S1 a S5: navegacao. S6: cesta (somente monitoramento).
const int trig[6] = {22, 24, 26, 28, 30, 32};
const int echo[6] = {23, 25, 27, 29, 31, 33};
int distancia[6];
const int limite = 25; // cm: ajustar apos testes

void parar() {
  for (int p = 5; p <= 12; p++) {
    digitalWrite(p, LOW);
  }
}

void avancar() {
  for (int p = 6; p <= 12; p += 2) {
    digitalWrite(p, HIGH);
    digitalWrite(p - 1, LOW);
  }
}

void girarDireita() {
  digitalWrite(12, HIGH); digitalWrite(11, LOW);
  digitalWrite(10, LOW); digitalWrite(9, HIGH);
  digitalWrite(8, HIGH); digitalWrite(7, LOW);
  digitalWrite(6, LOW); digitalWrite(5, HIGH);
}

void girarEsquerda() {
  digitalWrite(12, LOW); digitalWrite(11, HIGH);
  digitalWrite(10, HIGH); digitalWrite(9, LOW);
  digitalWrite(8, LOW); digitalWrite(7, HIGH);
  digitalWrite(6, HIGH); digitalWrite(5, LOW);
}

int medirDistancia(int t, int e) {
  digitalWrite(t, LOW);
  delayMicroseconds(2);
  digitalWrite(t, HIGH);
  delayMicroseconds(10);
  digitalWrite(t, LOW);
  unsigned long tempo = pulseIn(e, HIGH, 30000UL);
  delay(60); // um sensor por vez; reduz interferencia acustica
  if (tempo == 0) return -1; // sem eco: leitura invalida
  int cm = tempo * 0.0343 / 2.0;
  if (cm < 2 || cm > 400) return -1;
  return cm;
}

void setup() {
  Serial.begin(9600);
  for (int p = 5; p <= 12; p++) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  for (int i = 0; i < 6; i++) {
    pinMode(trig[i], OUTPUT);
    digitalWrite(trig[i], LOW);
    pinMode(echo[i], INPUT);
  }
}

void loop() {
  parar(); // nunca mover durante a varredura
  for (int i = 0; i < 6; i++) {
    distancia[i] = medirDistancia(trig[i], echo[i]);
    Serial.print(i + 1); Serial.print(": ");
    Serial.println(distancia[i]);
  }
  // O while verifica os cinco sensores de navegacao.
  int i = 0;
  bool leituraValida = true;
  while (i < 5) {
    if (distancia[i] == -1) leituraValida = false;
    i++;
  }
  if (!leituraValida) {
    parar();
  } else if (distancia[0] > limite && distancia[1] > limite
             && distancia[2] > limite) {
    avancar();
    delay(100);
  } else if (distancia[2] > limite && distancia[4] > limite) {
    girarDireita();
    delay(150);
  } else if (distancia[1] > limite && distancia[3] > limite) {
    girarEsquerda();
    delay(150);
  } else {
    parar();
  }
  parar(); // sempre parar antes de medir outra vez
}
