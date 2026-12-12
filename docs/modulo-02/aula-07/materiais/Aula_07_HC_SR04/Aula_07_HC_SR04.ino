// Aula 07 - Sensor ultrassonico frontal HC-SR04
const int trig = 22;
const int echo = 23;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  digitalWrite(trig, LOW);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  // Tempo de ida e volta, em microssegundos.
  unsigned long tempo = pulseIn(echo, HIGH, 30000UL);
  if (tempo == 0) {
    Serial.println("Sem eco valido");
  } else {
    float distancia = tempo * 0.0343 / 2.0;
    Serial.print("Distancia: ");
    Serial.print(distancia, 1);
    Serial.println(" cm");
  }
  delay(200);
}
