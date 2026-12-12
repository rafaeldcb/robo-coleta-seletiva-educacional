// AULA 10 - Navegacao experimental | Arduino Mega 2560
// TinyGPSPlus: instalar pelo Gerenciador de Bibliotecas da Arduino IDE.
// GPS TX -> D19; D18 -> divisor 2,2k/2,7k -> GPS RX; GND comum.
// Dois botoes entre D34/D35 e GND. S6 reservado para a Aula 11.
// Teste supervisionado, em area aberta, plana e sem pessoas.
#include <TinyGPS++.h>
#include <EEPROM.h> // biblioteca da memoria nao volatil do Arduino
TinyGPSPlus gps; // objeto que interpreta as mensagens NMEA

const int botaoInicial = 34;
const int botaoFinal = 35;
const int trig[5] = {22, 24, 26, 28, 30};
const int echo[5] = {23, 25, 27, 29, 31};
int dist[5];
const int limite = 25; // cm; ajustar conforme frenagem
const double deslocamentoMin = 8.0; // metros para estimar rumo
const double raioChegada = 10.0; // metros; chegada aproximada
const double tolerancia = 25.0; // graus
const int passo = 100; // ms de avanco entre verificacoes
const int maxPassos = 80; // limite por estimativa de rumo
const int maxTotal = 400; // limite de passos por percurso

// Enderecos da EEPROM: cada double ocupa 4 bytes no Mega.
// Reservamos 8 bytes por coordenada para manter os campos separados.
const int endMarcaInicial = 0, endMarcaFinal = 1;
const int endLatInicial = 8, endLonInicial = 16;
const int endLatFinal = 24, endLonFinal = 32;
const byte marcaValida = 165;
double latitudeInicial, longitudeInicial;
double latitudeDestino, longitudeDestino;
bool inicialGravado = false, finalGravado = false;
bool anteriorInicial = HIGH, anteriorFinal = HIGH;
bool partidaPendente = false; // aguarda soltar D34 antes de mover
bool emPercurso = false;

double latA, lonA; // referencia do deslocamento atual
int tentativas = 0, totalPassos = 0;

void parar() {
  // LOW nas entradas dos drivers: comando de parada.
  for (int p = 5; p <= 12; p++) digitalWrite(p, LOW);
}
void avancar() {
  // Pinos pares sao IN1/IN3; impares sao IN2/IN4.
  for (int p = 6; p <= 12; p += 2) {
    digitalWrite(p, HIGH); digitalWrite(p - 1, LOW);
  }
}
void girarDireita() {
  // Lado esquerdo avanca; direito recua. Confira polaridade.
  digitalWrite(12, HIGH); digitalWrite(11, LOW);
  digitalWrite(8, HIGH); digitalWrite(7, LOW);
  digitalWrite(10, LOW); digitalWrite(9, HIGH);
  digitalWrite(6, LOW); digitalWrite(5, HIGH);
}
void girarEsquerda() {
  digitalWrite(12, LOW); digitalWrite(11, HIGH);
  digitalWrite(8, LOW); digitalWrite(7, HIGH);
  digitalWrite(10, HIGH); digitalWrite(9, LOW);
  digitalWrite(6, HIGH); digitalWrite(5, LOW);
}
void lerGPS() {
  // while repete enquanto houver caracteres na porta Serial1.
  while (Serial1.available() > 0) {
    char c = Serial1.read();
    gps.encode(c); // interpreta um caractere NMEA
  }
}
bool posicaoValida() {
  // && significa E. HDOP e idade sao filtros, nao garantia de exatidao.
  return gps.location.isValid() && gps.location.age() < 2000UL
      && gps.hdop.isValid() && gps.hdop.age() < 2000UL
      && gps.hdop.hdop() <= 2.5;
}
bool coordenadaValida(double lat, double lon) {
  // Comparacoes tambem rejeitam NaN e valores fora dos limites.
  return lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0;
}
void carregarCoordenadas() {
  // get(endereco, variavel): le os bytes da EEPROM para a variavel.
  EEPROM.get(endLatInicial, latitudeInicial);
  EEPROM.get(endLonInicial, longitudeInicial);
  EEPROM.get(endLatFinal, latitudeDestino);
  EEPROM.get(endLonFinal, longitudeDestino);
  // A marca distingue uma gravacao de uma memoria ainda vazia.
  inicialGravado = EEPROM.read(endMarcaInicial) == marcaValida
      && coordenadaValida(latitudeInicial, longitudeInicial);
  finalGravado = EEPROM.read(endMarcaFinal) == marcaValida
      && coordenadaValida(latitudeDestino, longitudeDestino);
}
void gravarPontoInicial() {
  // So gravamos mediante clique e GPS valido, nunca a cada loop.
  if (!posicaoValida()) { Serial.println("GPS invalido"); return; }
  latitudeInicial = gps.location.lat();
  longitudeInicial = gps.location.lng();
  EEPROM.update(endMarcaInicial, 0); // invalida antes de alterar dados
  EEPROM.put(endLatInicial, latitudeInicial); // grava a variavel
  EEPROM.put(endLonInicial, longitudeInicial);
  EEPROM.update(endMarcaInicial, marcaValida); // confirma a gravacao
  inicialGravado = true;
  // Novo inicio exige novo destino; nao use uma rota antiga por engano.
  finalGravado = false;
  EEPROM.update(endMarcaFinal, 0);
  Serial.println("Ponto inicial gravado");
}
void gravarPontoFinal() {
  if (!posicaoValida()) { Serial.println("GPS invalido"); return; }
  latitudeDestino = gps.location.lat();
  longitudeDestino = gps.location.lng();
  EEPROM.update(endMarcaFinal, 0);
  EEPROM.put(endLatFinal, latitudeDestino);
  EEPROM.put(endLonFinal, longitudeDestino);
  EEPROM.update(endMarcaFinal, marcaValida);
  finalGravado = true;
  Serial.println("Ponto final gravado");
}
int medirDistancia(int t, int e) {
  // t e e sao os pinos TRIG e ECHO recebidos como parametros.
  digitalWrite(t, LOW); delayMicroseconds(2);
  digitalWrite(t, HIGH); delayMicroseconds(10);
  digitalWrite(t, LOW);
  unsigned long tempo = pulseIn(e, HIGH, 30000UL);
  // Aguarde entre disparos e continue lendo o GPS.
  unsigned long inicio = millis();
  while (millis() - inicio < 60UL) lerGPS();
  if (tempo == 0) return -1; // sem eco: leitura invalida
  int cm = tempo * 0.0343 / 2.0; // metade do percurso do som
  if (cm < 2 || cm > 400) return -1;
  return cm;
}
bool caminhoLivre() {
  parar(); // mede somente com motores parados
  for (int i = 0; i < 5; i++) {
    dist[i] = medirDistancia(trig[i], echo[i]);
    if (dist[i] <= limite) return false; // obstaculo ou leitura invalida
  }
  // Antes de mover, confirme GPS e botoes soltos.
  return posicaoValida()
      && digitalRead(botaoInicial) == HIGH
      && digitalRead(botaoFinal) == HIGH;
}
void encerrar() {
  parar();
  emPercurso = false;
  partidaPendente = false;
  Serial.println("Parado. Retorne ao inicio e clique D34 para novo percurso.");
}
void moverPor(int tempo) {
  // A funcao recebe milissegundos; o movimento ja foi escolhido.
  unsigned long inicio = millis();
  while (millis() - inicio < (unsigned long)tempo) lerGPS();
  parar();
}
void iniciarPercurso() {
  partidaPendente = false; // consome o clique de partida
  if (!inicialGravado || !finalGravado || !posicaoValida()) {
    Serial.println("Cadastre os dois pontos e confira GPS."); return;
  }
  latA = gps.location.lat(); lonA = gps.location.lng();
  // :: liga a funcao estatica ao nome da classe TinyGPSPlus.
  // distanceBetween calcula a distancia em metros entre dois pontos.
  double distancia = TinyGPSPlus::distanceBetween(latA, lonA,
      latitudeInicial, longitudeInicial);
  if (distancia > raioChegada) {
    Serial.println("Retorne ao ponto inicial."); return;
  }
  if (TinyGPSPlus::distanceBetween(latitudeInicial, longitudeInicial,
      latitudeDestino, longitudeDestino) <= 2.0 * raioChegada) {
    Serial.println("Pontos muito proximos para este ensaio."); return;
  }
  tentativas = 0; totalPassos = 0;
  emPercurso = true;
  Serial.println("Percurso autorizado pelo botao D34");
}
void navegarAteDestino() {
  // Uma chamada realiza apenas uma etapa; loop volta a ler os botoes.
  if (!posicaoValida()) { encerrar(); return; }
  double latB = gps.location.lat(), lonB = gps.location.lng();
  double distancia = TinyGPSPlus::distanceBetween(latB, lonB,
      latitudeDestino, longitudeDestino);
  Serial.print("Distancia (m): "); Serial.println(distancia);
  if (distancia <= raioChegada) {
    Serial.println("Destino aproximado alcancado"); encerrar(); return;
  }
  if (totalPassos >= maxTotal || tentativas >= maxPassos) {
    encerrar(); return; // evita tentativas indefinidas
  }
  double deslocamento = TinyGPSPlus::distanceBetween(latA, lonA, latB, lonB);
  if (!caminhoLivre()) { encerrar(); return; }
  // Quando ha deslocamento suficiente, estima o rumo e corrige.
  bool houveGiro = false;
  if (deslocamento >= deslocamentoMin) {
    // courseTo calcula o rumo geográfico a partir do norte, em graus.
    double rumo = TinyGPSPlus::courseTo(latA, lonA, latB, lonB);
    double alvo = TinyGPSPlus::courseTo(latB, lonB,
        latitudeDestino, longitudeDestino);
    double erro = alvo - rumo;
    // Reduz a diferenca ao menor giro, entre -180 e 180 graus.
    while (erro > 180.0) erro -= 360.0;
    while (erro < -180.0) erro += 360.0;
    Serial.print("Rumo/alvo/erro: "); Serial.print(rumo);
    Serial.print(" / "); Serial.print(alvo);
    Serial.print(" / "); Serial.println(erro);
    // O giro de 150 ms nao corresponde a um angulo garantido.
    if (erro > tolerancia) { girarDireita(); moverPor(150); houveGiro = true; }
    else if (erro < -tolerancia) { girarEsquerda(); moverPor(150); houveGiro = true; }
    else { avancar(); moverPor(passo); }
    latA = latB; lonA = lonB; // nova referencia para o proximo trecho
    tentativas = 0;
  } else {
    // Ainda nao sabemos o rumo: avance um pouco em linha reta.
    avancar(); moverPor(passo);
    tentativas++;
  }
  totalPassos++;
  // Espera uma nova posicao, com motores parados e prazo definido.
  gps.location.lat(); // limpa a marca de atualizacao anterior
  unsigned long inicio = millis();
  while (!gps.location.isUpdated() && millis() - inicio < 2000UL) lerGPS();
  if (!gps.location.isUpdated() || !posicaoValida()) { encerrar(); return; }
  if (houveGiro) { // a nova reta comeca depois do giro
    latA = gps.location.lat(); lonA = gps.location.lng();
  }
}
void setup() {
  for (int p = 5; p <= 12; p++) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  for (int i = 0; i < 5; i++) {
    pinMode(trig[i], OUTPUT); digitalWrite(trig[i], LOW);
    pinMode(echo[i], INPUT);
  }
  // INPUT_PULLUP liga o resistor interno: solto HIGH, pressionado LOW.
  pinMode(botaoInicial, INPUT_PULLUP);
  pinMode(botaoFinal, INPUT_PULLUP);
  // Nao interpretar botao ja pressionado ao ligar como novo clique.
  anteriorInicial = digitalRead(botaoInicial);
  anteriorFinal = digitalRead(botaoFinal);
  Serial.begin(9600); Serial1.begin(9600);
  carregarCoordenadas();
  Serial.println("D34: inicio/partida; D35: destino. Aguarde GPS valido.");
}
void loop() {
  parar(); lerGPS();
  bool b1 = digitalRead(botaoInicial), b2 = digitalRead(botaoFinal);
  // INPUT_PULLUP: um novo clique muda de HIGH para LOW.
  bool clique1 = anteriorInicial == HIGH && b1 == LOW;
  bool clique2 = anteriorFinal == HIGH && b2 == LOW;
  if (clique1 || clique2) {
    // Debounce: confirme o contato depois de 30 ms.
    unsigned long inicio = millis();
    while (millis() - inicio < 30UL) lerGPS();
    b1 = digitalRead(botaoInicial); b2 = digitalRead(botaoFinal);
    clique1 = clique1 && b1 == LOW;
    clique2 = clique2 && b2 == LOW;
  }
  anteriorInicial = b1; anteriorFinal = b2;

  // Durante o percurso, qualquer botao solicita parada.
  // Nao gravamos coordenadas nem iniciamos outra viagem nessa etapa.
  if (emPercurso) {
    if (b1 == LOW || b2 == LOW) encerrar();
    else navegarAteDestino();
    return;
  }
  // Os dois botoes juntos cancelam uma partida pendente.
  if (b1 == LOW && b2 == LOW) {
    partidaPendente = false;
    return;
  }
  if (clique1 && b2 == HIGH) {
    if (!inicialGravado) {
      gravarPontoInicial(); // primeiro clique: grava a origem
    } else if (finalGravado) {
      // Ambos cadastrados: D34 nao altera a EEPROM.
      partidaPendente = true;
      Serial.println("Solte D34 para iniciar no ponto inicial.");
    } else {
      gravarPontoInicial(); // permite corrigir a origem antes do destino
    }
  } else if (clique2 && b1 == HIGH) {
    partidaPendente = false;
    if (inicialGravado) gravarPontoFinal();
    else Serial.println("Grave primeiro o inicio em D34.");
  }
  // Mantenha os motores parados enquanto o botao estiver pressionado.
  // Depois de soltar, valide GPS e proximidade do inicio antes de partir.
  if (partidaPendente && b1 == HIGH && b2 == HIGH) iniciarPercurso();
}
