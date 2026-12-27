# Painel Kiara — ESP32-C3 + ST7789

Projeto de painel animado para um display ST7789 de **320 × 240 pixels**, usando uma placa **ESP32-C3 Super Mini**. O projeto não utiliza Wi-Fi, NTP nem consulta de data.

## Sequência de exibição

1. GIF de Natal em tela cheia — **6 segundos**.
2. Imagem `aafnaf` — **5 segundos**.
3. Imagem `fort` — **5 segundos**.
4. Imagem `peaak` — **5 segundos**.
5. Imagem `vava` — **5 segundos**.
6. GIF da Kiara — reprodução contínua em loop.

## Hardware e pinos

- Placa: ESP32-C3 Super Mini
- Display: ST7789, resolução 320 × 240
- MOSI: GPIO 6
- SCLK: GPIO 4
- CS: GPIO 7
- DC: GPIO 3
- RST: GPIO 10
- SPI do display: 40 MHz

A inicialização do display e a configuração dos pinos estão no arquivo `.ino`.

## Bibliotecas necessárias

Instale estas bibliotecas pela Arduino IDE (Gerenciar Bibliotecas):

- **Adafruit GFX Library**
- **Adafruit ST7735 and ST7789 Library**
- **AnimatedGIF**

As bibliotecas também podem instalar dependências adicionais automaticamente pela Arduino IDE.

## Arquivos do projeto

Todos os arquivos abaixo ficam juntos na pasta `painel_kiara_natal_animado/`, como esperado pelo sketch Arduino:

- `painel_kiara_natal_animado.ino` — código principal.
- `imagens.h` — imagens `aafnaf`, `fort`, `peaak` e `vava`.
- `natal_gif.h` — GIF de Natal convertido para 320 × 240.
- `kiara.h` — dados do GIF da Kiara.
- `natal_320x240_6s.gif` — arquivo GIF de referência/visualização.
- `natal_preview_first_frame.png` e `natal_preview_mid_frame.png` — prévias do GIF de Natal.

## Como abrir na Arduino IDE

1. Baixe este repositório como ZIP e extraia a pasta.
2. Abra `painel_kiara_natal_animado/painel_kiara_natal_animado.ino`.
3. Confirme que as três bibliotecas listadas acima estão instaladas.
4. Selecione sua placa ESP32-C3 e a porta correta.
5. Compile e envie o programa para a placa.

**Importante:** não separe nem renomeie os arquivos `.h`; eles precisam continuar na mesma pasta do arquivo `.ino`.

## Observações

- O GIF de Natal é reproduzido uma vez ao ligar o painel.
- Depois, as quatro imagens aparecem por 5 segundos cada.
- O GIF da Kiara fica em loop contínuo, sem limpar a tela entre os ciclos.
- A orientação atual do display está configurada por `tft.setRotation(1)`.
