// Aula 12 - Menu de residuos. Somente bancada, sem motores.
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
const int enderecoOLED = 0x3C; // ajuste conforme o scanner
Adafruit_SSD1306 tela(128, 64, &Wire, -1);
const int anterior = 36, proximo = 37;
const int confirmar = 38, cancelar = 39;
const char* residuos[4] = {"Papel", "Plastico", "Vidro", "Metal"};
int opcao = 0; // indice de 0 a 3
bool confirmado = false;

// Devolve true uma vez por clique completo (pressionar e soltar).
bool clique(int pino) {
  if (digitalRead(pino) == LOW) {
    delay(30); // debounce na pressao
    if (digitalRead(pino) == LOW) {
      while (digitalRead(pino) == LOW) { delay(5); }
      delay(30); // debounce na soltura
      return true;
    }
  }
  return false;
}

void mostrarMenu() {
  tela.clearDisplay();
  tela.setTextColor(SSD1306_WHITE);
  tela.setTextSize(1);
  tela.setCursor(0, 0);
  if (confirmado) tela.println("CONFIRMADO");
  else tela.println("SELECIONE");
  tela.setTextSize(2);
  tela.setCursor(0, 18);
  tela.print(residuos[opcao]);
  tela.setTextSize(1);
  tela.setCursor(0, 42);
  if (confirmado) tela.println("Vermelho: voltar");
  else {
    tela.print(opcao + 1);
    tela.println("/4");
    tela.println("Verde: OK");
  }
  tela.display();
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  pinMode(anterior, INPUT_PULLUP);
  pinMode(proximo, INPUT_PULLUP);
  pinMode(confirmar, INPUT_PULLUP);
  pinMode(cancelar, INPUT_PULLUP);
  if (!tela.begin(SSD1306_SWITCHCAPVCC, enderecoOLED)) {
    Serial.println("Falha na inicializacao");
    while (true) { delay(100); }
  }
  mostrarMenu();
}

void loop() {
  // Cancelar tem prioridade e reinicia a selecao.
  if (clique(cancelar)) {
    confirmado = false;
    opcao = 0;
    mostrarMenu();
  } else if (!confirmado) {
    if (clique(anterior)) {
      opcao--;
      if (opcao < 0) opcao = 3;
      mostrarMenu();
    } else if (clique(proximo)) {
      opcao++;
      if (opcao > 3) opcao = 0;
      mostrarMenu();
    } else if (clique(confirmar)) {
      confirmado = true;
      Serial.print("Residuo selecionado: ");
      Serial.println(residuos[opcao]);
      mostrarMenu();
    }
  }
}
