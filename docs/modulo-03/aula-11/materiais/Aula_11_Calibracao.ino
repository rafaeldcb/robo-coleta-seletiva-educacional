// AULA 11 - Calibracao da cesta | Arduino Mega 2560
// Teste com motores desalimentados. Abra o Monitor Serial a 9600.
const int trig = 32; // envia o pulso ultrassonico
const int echo = 33; // recebe o tempo de ida e volta

int medirDistancia() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  // Timeout de 30 ms evita esperar indefinidamente pelo eco.
  unsigned long tempo = pulseIn(echo, HIGH, 30000UL);
  if (tempo == 0) return -1; // sem eco: nao significa cesta vazia
  int cm = tempo * 0.0343 / 2.0; // velocidade do som, ida e volta
  if (cm < 2 || cm > 400) return -1;
  return cm;
}

void setup() {
  pinMode(trig, OUTPUT);
  digitalWrite(trig, LOW);
  pinMode(echo, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Registre cinco medidas para cada condicao da cesta.
  for (int i = 0; i < 5; i++) {
    int distancia = medirDistancia();
    Serial.print(i + 1);
    Serial.print(": ");
    if (distancia == -1) Serial.println("Leitura invalida");
    else {
      Serial.print(distancia);
      Serial.println(" cm");
    }
    delay(200); // separa os disparos do sensor
  }
  Serial.println("--- Nova serie ---");
  delay(1000);
}
