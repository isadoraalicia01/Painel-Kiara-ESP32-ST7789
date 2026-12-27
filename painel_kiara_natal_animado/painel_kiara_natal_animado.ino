#include <SPI.h>
#include <pgmspace.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <AnimatedGIF.h>

#include "imagens.h"
#include "natal_gif.h"
#include "kiara.h"

// ESP32-C3 Super Mini + ST7789 320x240
// Sequencia: GIF Natal (~6s) -> aafnaf, fort, peaak, vava (5s cada)
// -> GIF Kiara em repeticao continua. Sem Wi-Fi e sem consulta de data.

#define TFT_MOSI 6
#define TFT_SCLK 4
#define TFT_CS   7
#define TFT_DC   3
#define TFT_RST  10

#define DISPLAY_WIDTH  320
#define DISPLAY_HEIGHT 240
#define DISPLAY_SPI_HZ 40000000UL

Adafruit_ST7789 tft(&SPI, TFT_CS, TFT_DC, TFT_RST);
AnimatedGIF gif;

// imagens.h deste projeto: imagem1=aafnaf, imagem2=fort,
// imagem3=peaak e imagem4=vava.
const uint16_t* const listaImagens[TOTAL_IMAGENS] = {
  imagem1, // aafnaf
  imagem2, // fort
  imagem3, // peaak
  imagem4  // vava
};

static uint16_t bufferImagem[2048];
static uint16_t gifBuffer[DISPLAY_WIDTH];

const uint32_t TEMPO_NATAL_MS = 6000UL;
const uint32_t TEMPO_CADA_IMAGEM_MS = 5000UL;

uint32_t instanteImagemMs = 0;
uint8_t indiceImagem = 0;
bool gifKiaraAberto = false;

// Mesmo caminho RGB565 confirmado no projeto anterior:
// LITTLE_ENDIAN_PIXELS + paleta pPalette + writePixels(..., false, false).
void GIFDraw(GIFDRAW *pDraw) {
  if (pDraw == nullptr) return;

  uint8_t *pixels = pDraw->pPixels;
  uint16_t *palette = pDraw->pPalette;

  int16_t x = pDraw->iX;
  int16_t y = pDraw->iY + pDraw->y;
  int16_t w = pDraw->iWidth;

  if (y < 0 || y >= DISPLAY_HEIGHT || w <= 0) return;

  if (x < 0) {
    int16_t skip = -x;
    pixels += skip;
    w -= skip;
    x = 0;
  }
  if (x >= DISPLAY_WIDTH) return;
  if (x + w > DISPLAY_WIDTH) w = DISPLAY_WIDTH - x;
  if (w <= 0) return;

  bool temTransparencia = pDraw->ucHasTransparency;
  if (pDraw->ucDisposalMethod == 2 && temTransparencia) {
    for (int16_t i = 0; i < w; i++) {
      if (pixels[i] == pDraw->ucTransparent)
        pixels[i] = pDraw->ucBackground;
    }
    temTransparencia = false;
  }

  int16_t i = 0;
  while (i < w) {
    if (temTransparencia) {
      while (i < w && pixels[i] == pDraw->ucTransparent) i++;
    }

    int16_t inicio = i;
    int16_t quantidade = 0;
    while (i < w) {
      if (temTransparencia && pixels[i] == pDraw->ucTransparent) break;
      gifBuffer[quantidade++] = palette[pixels[i]];
      i++;
    }

    if (quantidade > 0) {
      tft.startWrite();
      tft.setAddrWindow(x + inicio, y, quantidade, 1);
      tft.writePixels(gifBuffer, quantidade, false, false);
      tft.endWrite();
    }
  }
}

void mostrarImagem(const uint16_t* imagem) {
  const uint32_t totalPixels = (uint32_t)LARGURA_IMAGEM * ALTURA_IMAGEM;

  tft.startWrite();
  tft.setAddrWindow(0, 0, LARGURA_IMAGEM, ALTURA_IMAGEM);

  for (uint32_t inicio = 0; inicio < totalPixels; inicio += 2048) {
    const uint16_t quantidade = (totalPixels - inicio > 2048)
                                  ? 2048
                                  : (uint16_t)(totalPixels - inicio);
    for (uint16_t i = 0; i < quantidade; i++) {
      bufferImagem[i] = pgm_read_word(imagem + inicio + i);
    }
    tft.writePixels(bufferImagem, quantidade, true, false);
  }
  tft.endWrite();
}

void reproduzirNatalUmaVez() {
  // O GIF de Natal ja tem canvas 320x240 e duracao exata de 6 segundos.
  // Cada quadro cobre a tela inteira; nao e necessario limpar o display antes.
  if (!gif.openFLASH((uint8_t *)natalGif, (int)sizeof(natalGif), GIFDraw)) {
    Serial.printf("Falha ao abrir GIF de Natal. Erro: %d\n", gif.getLastError());
    return;
  }

  Serial.printf("GIF Natal aberto: %d x %d; %d quadros.\n",
                gif.getCanvasWidth(), gif.getCanvasHeight(), 48);

  // Reproduz uma unica vez: a soma dos atrasos dos 48 quadros e 6000 ms.
  // Assim, o fim do GIF coincide com a troca para a primeira imagem.
  while (gif.playFrame(true, nullptr)) {
    yield();
  }

  gif.close();
}

void abrirKiaraContinuamente() {
  if (gifKiaraAberto) return;

  // Fundo aplicado uma única vez. Não há limpeza entre os loops da Kiara.
  tft.fillScreen(ST77XX_BLACK);
  if (!gif.openFLASH((uint8_t *)kiaraGif, (int)sizeof(kiaraGif), GIFDraw)) {
    Serial.printf("Falha ao abrir GIF Kiara. Erro: %d\n", gif.getLastError());
    return;
  }

  gifKiaraAberto = true;
  Serial.printf("GIF Kiara aberto: %d x %d.\n",
                gif.getCanvasWidth(), gif.getCanvasHeight());
}

void setup() {
  Serial.begin(115200);
  delay(150);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.init(240, 320);
  tft.invertDisplay(false);
  tft.setSPISpeed(DISPLAY_SPI_HZ);
  tft.setRotation(1);

  // A mesma configuracao que deixou as cores da Kiara corretas.
  gif.begin(LITTLE_ENDIAN_PIXELS);

  Serial.println("Iniciando GIF de Natal (um ciclo de 6 segundos)...");
  reproduzirNatalUmaVez();

  // Depois do Natal: primeira imagem do slideshow.
  indiceImagem = 0;
  mostrarImagem(listaImagens[indiceImagem]);
  instanteImagemMs = millis();
  Serial.println("Slideshow: aafnaf -> fort -> peaak -> vava.");
}

void loop() {
  if (!gifKiaraAberto) {
    if ((uint32_t)(millis() - instanteImagemMs) >= TEMPO_CADA_IMAGEM_MS) {
      indiceImagem++;

      if (indiceImagem < TOTAL_IMAGENS) {
        mostrarImagem(listaImagens[indiceImagem]);
        instanteImagemMs = millis();
        Serial.printf("Imagem %u de %u.\n", indiceImagem + 1, TOTAL_IMAGENS);
      } else {
        abrirKiaraContinuamente();
      }
    }
    return;
  }

  // Kiara em loop contínuo, sem tela preta entre ciclos.
  if (!gif.playFrame(true, nullptr)) {
    gif.reset();
  }
  yield();
}
