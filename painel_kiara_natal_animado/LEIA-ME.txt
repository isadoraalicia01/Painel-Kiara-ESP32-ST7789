PAINEL KIARA + NATAL ANIMADO
ESP32-C3 Super Mini + ST7789 320x240

SEQUENCIA
1. GIF de Natal animado, tela cheia 320x240: 6 segundos.
2. aafnaf: 5 segundos.
3. fort: 5 segundos.
4. peaak: 5 segundos.
5. vava: 5 segundos.
6. GIF da Kiara em loop continuo, sem limpar a tela entre ciclos.

ARQUIVOS
- painel_kiara_natal_animado.ino
- imagens.h (imagem1=aafnaf, imagem2=fort, imagem3=peaak, imagem4=vava)
- natal_gif.h (GIF de Natal 320x240, 48 quadros, 6000 ms)
- kiara.h (GIF Kiara 320x240)

BIBLIOTECAS
- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library
- AnimatedGIF

PINOS
MOSI=6, SCLK=4, CS=7, DC=3, RST=10
SPI=40 MHz

INSTALACAO
1. Mantenha os arquivos .ino e .h juntos na mesma pasta.
2. Abra painel_kiara_natal_animado.ino no Arduino IDE.
3. Instale as bibliotecas listadas acima.
4. Selecione a placa ESP32-C3 e a porta correta, compile e grave.

Nao usa Wi-Fi, NTP nem consulta de data. A animacao de Natal aparece sempre
ao ligar.
