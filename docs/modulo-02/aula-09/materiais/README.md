# Aula 09 | Módulo GPS NEO-6M

## Arquivos para download

- [Slides em PowerPoint editável](Aula_09_Slides.pptx)
- [Slides em PDF](Aula_09_Slides.pdf)
- [Material impresso (PDF)](Aula_09_Material_Impresso.pdf)
- [Teste da comunicação serial (.ino)](Aula_09_GPS_Teste_Serial.ino)
- [Leitura das coordenadas (.ino)](Aula_09_GPS_Coordenadas.ino)
- [Guia da biblioteca TinyGPSPlus (PDF)](Aula_09_Guia_Biblioteca.pdf)
- [Checklist de testes (PDF)](Aula_09_Checklist_Testes.pdf)
- [Mapa permanente dos pinos (CSV)](Mapa_Pinos_Projeto.csv)
- [Funcionamento do GPS (PNG)](Aula_09_Funcionamento_GPS.png)
- [Funcionamento do GPS (PDF)](Aula_09_Funcionamento_GPS.pdf)
- [Latitude e longitude (PNG)](Aula_09_Coordenadas.png)
- [Latitude e longitude (PDF)](Aula_09_Coordenadas.pdf)
- [Esquema de ligação (PNG)](Aula_09_Esquema.png)
- [Esquema de ligação (PDF)](Aula_09_Esquema.pdf)

Arduino Mega 2560 e módulo GY-GPS6MV2. TX do GPS → D19 (RX1); D18 (TX1) → divisor de tensão → RX do GPS; GND comum. Divisor: 2,2 kΩ em série e 2,7 kΩ do RX ao GND (aprox. 2,76 V com entrada de 5 V). Confira a tensão lógica real da placa antes de conectar. Confirme a tensão de alimentação e os níveis lógicos da placa. Preserve todas as reservas anteriores. Faça os testes com os motores desligados e em céu aberto.

**Revisão:** os seis arquivos atualizados foram enviados ao repositório; a ligação inclui TX1 → RX do GPS por divisor de tensão.
