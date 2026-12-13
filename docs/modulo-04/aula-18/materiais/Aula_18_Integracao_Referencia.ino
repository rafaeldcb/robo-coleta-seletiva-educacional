// AULA 13 - Integracao: cinco pontos e selecao por cor | Arduino Mega 2560
// TinyGPSPlus: instalar pelo Gerenciador de Bibliotecas da Arduino IDE.
// GPS TX -> D19; D18 -> divisor 2,2k/2,7k -> GPS RX; GND comum.
// Dois botoes entre D34/D35 e GND. S6 (cesta): TRIG D32, ECHO D33.
// Teste supervisionado, em area aberta, plana e sem pessoas.
#include <TinyGPS++.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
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

// Layout novo: assinatura em 88..91, marcas em 0..4.
// Na primeira execucao, invalida as marcas das aulas anteriores.
const byte marcaValida = 165;
const int cores[4] = {36, 37, 38, 39};
const char* nomes[5] = {"Coleta", "Papel", "Metal", "Vidro", "Plastico"};
double lat[5], lon[5];
bool gravado[5];
double latitudeInicial, longitudeInicial, latitudeDestino, longitudeDestino;
bool inicialGravado = false, finalGravado = false;
Adafruit_SSD1306 tela(128, 64, &Wire, -1);
const int enderecoOLED = 0x3C;
bool cadastro = false;
bool aguardandoMaterial = false;
bool precisaSoltar = true;
int ultimoBotao = -1;
void mensagem(const char* linha1, const char* linha2) {
  tela.clearDisplay();
  tela.setTextColor(SSD1306_WHITE);
  tela.setTextSize(1); tela.setCursor(0, 0);
  tela.println(linha1); tela.setCursor(0, 24); tela.println(linha2);
  tela.display();
}
bool botoesSoltos() {
  for (int p = 34; p <= 39; p++) if (digitalRead(p) == LOW) return false;
  return true;
}
// Limiar de exemplo: calibre com a cesta real antes de usar.
const int trigCesta = 32, echoCesta = 33;
const int limiteOcupada = 10; // cm: objeto proximo
const int limiteVazia = 14;   // cm: fundo da cesta mais distante
const int leiturasNecessarias = 3;
int contVazia = 0, contOcupada = 0;
bool armado = false; // exige cesta vazia no inicio antes de aceitar objeto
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
int enderecoLat(int i) { return 8 + 16 * i; }
int enderecoLon(int i) { return 16 + 16 * i; }
void carregarCoordenadas() {
  // Assinatura distinta: evita interpretar os pontos antigos como destinos novos.
  const unsigned long assinatura = 0x41313301UL;
  unsigned long lida;
  EEPROM.get(88, lida);
  if (lida != assinatura) {
    for (int i = 0; i < 5; i++) EEPROM.update(i, 0);
    EEPROM.put(88, assinatura);
  }
  for (int i = 0; i < 5; i++) {
    EEPROM.get(enderecoLat(i), lat[i]);
    EEPROM.get(enderecoLon(i), lon[i]);
    gravado[i] = EEPROM.read(i) == marcaValida && coordenadaValida(lat[i], lon[i]);
  }
  inicialGravado = gravado[0];
  latitudeInicial = lat[0]; longitudeInicial = lon[0];
}
bool gravarPonto(int i) {
  if (!posicaoValida()) { mensagem("GPS INVALIDO", "Tente novamente"); return false; }
  lat[i] = gps.location.lat(); lon[i] = gps.location.lng();
  EEPROM.update(i, 0); // invalida antes de escrever
  EEPROM.put(enderecoLat(i), lat[i]);
  EEPROM.put(enderecoLon(i), lon[i]);
  EEPROM.update(i, marcaValida); // confirma somente ao final
  gravado[i] = true;
  if (i == 0) {
    inicialGravado = true;
    latitudeInicial = lat[0]; longitudeInicial = lon[0];
  }
  mensagem(nomes[i], "Ponto cadastrado");
  return true;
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
// Retorna 1 (ocupada), 0 (vazia) ou -1 (incerta/invalida).
// int permite tres estados; bool sozinho nao distingue falha de ausencia.
int estadoCesta() {
  int cm = medirDistancia(trigCesta, echoCesta);
  if (cm < 2) return -1; // sem eco ou abaixo do alcance
  if (cm <= limiteOcupada) return 1;
  if (cm >= limiteVazia) return 0;
  return -1; // faixa intermediaria: nao autoriza movimento
}

// Reinicia a autorizacao; uma nova viagem exige nova cesta vazia na origem.
void desarmarCesta() {
  armado = false;
  aguardandoMaterial = false;
  contVazia = 0;
  contOcupada = 0;
}

bool pertoDoInicio() {
  if (!inicialGravado || !posicaoValida()) return false;
  return TinyGPSPlus::distanceBetween(gps.location.lat(), gps.location.lng(),
      latitudeInicial, longitudeInicial) <= raioChegada;
}

bool caminhoLivre() {
  parar(); // mede somente com motores parados
  for (int i = 0; i < 5; i++) {
    dist[i] = medirDistancia(trig[i], echo[i]);
    if (dist[i] <= limite) return false; // obstaculo ou leitura invalida
  }
  // Antes de mover, confirme a presenca do residuo, GPS e botoes soltos.
  if (estadoCesta() != 1) return false;
  return posicaoValida()
      && botoesSoltos();
}
void encerrar() {
  parar();
  emPercurso = false;
  desarmarCesta();
  mensagem("PARADO", "Retire e retorne");
  precisaSoltar = true;
  Serial.println("Parado. Retire o objeto e retorne ao inicio.");
}
void moverPor(int tempo) {
  // A funcao recebe milissegundos; o movimento ja foi escolhido.
  unsigned long inicio = millis();
  while (millis() - inicio < (unsigned long)tempo) {
    lerGPS();
    if (!botoesSoltos()) {
      encerrar(); return;
    }
  }
  parar();
}
void iniciarPercurso() {
  desarmarCesta(); // consome a autorizacao; exige novo ciclo apos parar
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
  mensagem("EM MOVIMENTO", "Navegacao GPS");
}
void navegarAteDestino() {
  // Uma chamada realiza apenas uma etapa; loop volta a ler os botoes.
  if (!posicaoValida()) { encerrar(); return; }
  double latB = gps.location.lat(), lonB = gps.location.lng();
  double distancia = TinyGPSPlus::distanceBetween(latB, lonB,
      latitudeDestino, longitudeDestino);
  Serial.print("Distancia (m): "); Serial.println(distancia);
  if (distancia <= raioChegada) {
    encerrar(); mensagem("DESTINO ALCANCADO", "Retire o residuo"); return;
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
  if (!emPercurso) return; // parada solicitada durante o movimento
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

// Le um clique completo sem bloquear a leitura do GPS.
// -1: nenhum clique; 0..5: D34..D39.
int lerClique() {
  if (precisaSoltar) {
    if (botoesSoltos()) { precisaSoltar = false; ultimoBotao = -1; }
    return -1;
  }
  int pressionado = -1, quantidade = 0;
  for (int p = 34; p <= 39; p++) {
    if (digitalRead(p) == LOW) { pressionado = p - 34; quantidade++; }
  }
  if (quantidade > 1) { precisaSoltar = true; ultimoBotao = -1; return -1; }
  if (quantidade == 1) {
    if (ultimoBotao != -1 && ultimoBotao != pressionado) {
      precisaSoltar = true; ultimoBotao = -1; return -1;
    }
    unsigned long inicio = millis();
    while (millis() - inicio < 30UL) lerGPS();
    if (digitalRead(34 + pressionado) == LOW) ultimoBotao = pressionado;
    return -1;
  }
  if (ultimoBotao >= 0) {
    unsigned long inicio = millis();
    while (millis() - inicio < 30UL) lerGPS();
    if (!botoesSoltos()) return -1;
    int resultado = ultimoBotao; ultimoBotao = -1; return resultado;
  }
  return -1;
}
void setup() {
  for (int p = 5; p <= 12; p++) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  for (int i = 0; i < 5; i++) {
    pinMode(trig[i], OUTPUT); digitalWrite(trig[i], LOW); pinMode(echo[i], INPUT);
  }
  pinMode(trigCesta, OUTPUT); digitalWrite(trigCesta, LOW); pinMode(echoCesta, INPUT);
  for (int p = 34; p <= 39; p++) pinMode(p, INPUT_PULLUP);
  Serial.begin(9600); Serial1.begin(9600); Wire.begin();
  if (!tela.begin(SSD1306_SWITCHCAPVCC, enderecoOLED)) {
    parar(); Serial.println("Falha OLED"); while (true) { delay(100); }
  }
  carregarCoordenadas();
  mensagem("ROBO COLETOR", "D34 coleta / D35 dest");
}
void loop() {
  parar(); lerGPS();
  if (emPercurso) {
    if (!botoesSoltos()) encerrar();
    else navegarAteDestino();
    return;
  }
  int clique = lerClique();
  if (clique == 0) { // D34: grava coleta, inclusive atualizacao
    cadastro = false; desarmarCesta(); gravarPonto(0); return;
  }
  if (clique == 1) { // D35 alterna modo de cadastro
    cadastro = !cadastro; desarmarCesta();
    if (cadastro) mensagem("CADASTRAR DESTINO", "Pressione a cor");
    else mensagem("CADASTRO CANCELADO", "Retorne a coleta");
    return;
  }
  if (cadastro) {
    if (clique >= 2 && gravarPonto(clique - 1)) cadastro = false;
    return; // nunca navega no modo cadastro
  }
  if (!pertoDoInicio()) { desarmarCesta(); return; }
  bool menuJaAberto = aguardandoMaterial;
  int estado = estadoCesta();
  if (!pertoDoInicio()) { desarmarCesta(); return; }
  if (!armado) {
    if (estado == 0) contVazia++; else contVazia = 0;
    if (contVazia >= leiturasNecessarias) {
      armado = true; mensagem("AGUARDANDO", "Coloque o residuo");
    }
  } else {
    if (estado == -1) { desarmarCesta(); mensagem("LEITURA INCERTA", "Confira a cesta"); return; }
    if (estado == 1) { if (contOcupada < leiturasNecessarias) contOcupada++; } else { contOcupada = 0; aguardandoMaterial = false; }
    if (contOcupada >= leiturasNecessarias && !aguardandoMaterial) {
      aguardandoMaterial = true; mensagem("SELECIONE RESIDUO", "Pressione a cor");
    }
    if (menuJaAberto && aguardandoMaterial && clique >= 2 && estado == 1 && botoesSoltos()) {
      int i = clique - 1; // D36 -> 1 (Papel), D39 -> 4 (Plastico)
      if (!gravado[i]) { mensagem(nomes[i], "Destino nao gravado"); return; }
      latitudeDestino = lat[i]; longitudeDestino = lon[i]; finalGravado = true;
      iniciarPercurso(); // valida origem e distancia; caminhoLivre antes de mover
      if (!emPercurso) mensagem("PARTIDA NEGADA", "Confira GPS/pontos");
    }
  }
}
