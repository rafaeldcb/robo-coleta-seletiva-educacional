# Aula 10 | Montagem do GPS e introdução à navegação do robô

## Arquivos para download

- [Slides em PowerPoint editável](Aula_10_Slides.pptx)
- [Slides em PDF](Aula_10_Slides.pdf)
- [Material impresso](Aula_10_Material_Impresso.pdf)
- [Código Arduino comentado](Aula_10_Navegacao/Aula_10_Navegacao.ino)
- [Mapa permanente dos pinos](Mapa_Pinos_Projeto.csv)
- [Checklist de montagem e testes](Aula_10_Checklist_Testes.pdf)
- [Esquema do GPS (PNG)](Aula_10_Esquema_GPS.png)
- [Esquema do GPS (PDF)](Aula_10_Esquema_GPS.pdf)
- [Esquema dos botões (PNG)](Aula_10_Esquema_Botoes.png)
- [Esquema dos botões (PDF)](Aula_10_Esquema_Botoes.pdf)
- [Pull-up interno (PNG)](Aula_10_Pullup.png)
- [Pull-up interno (PDF)](Aula_10_Pullup.pdf)
- [Distância e direção (PNG)](Aula_10_Distancia_Direcao.png)
- [Distância e direção (PDF)](Aula_10_Distancia_Direcao.pdf)
- [Azimute (PNG)](Aula_10_Azimute.png)
- [Azimute (PDF)](Aula_10_Azimute.pdf)
- [Fluxograma (PNG)](Aula_10_Fluxograma.png)
- [Fluxograma (PDF)](Aula_10_Fluxograma.pdf)

Arduino Mega 2560. Botões D34 (ponto inicial) e D35 (ponto final) gravam coordenadas na EEPROM. Após cadastrar os dois pontos, retorne ao início, clique novamente em D34 e solte para iniciar, sem sobrescrever a origem. S6 (D32/D33) permanece reservado para a Aula 11. Preserve a pinagem anterior. Calibre os limites e teste sob supervisão em área aberta e delimitada.

Botões de quatro terminais: use um terminal de cada par, com INPUT_PULLUP interno (solto HIGH, pressionado LOW). Confirme os pares com multímetro e mantenha o debounce por software.
