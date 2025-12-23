#include <WiFi.h>
#include <esp_now.h>
#include <FastLED.h>

// --- LED STRIP ------------
#define LED_PIN     5
#define NUM_LEDS    60
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];

// ---- DATOS RECIBIDOS ----------------
typedef struct {
  bool colorColocado;
  bool emocionColocado;
  uint8_t r, g, b;
  uint8_t efecto;
} TagData;

TagData data;


// ------ CALLBACK ESP-NOW ------------------
void onReceive(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));
}

// ----- EFECTOS ----------------
void efectoSolido(CRGB color) {
  fill_solid(leds, NUM_LEDS, color);
}

void efectoRabia(CRGB color) {
  fadeToBlackBy(leds, NUM_LEDS, 10);
  int pos = random16(NUM_LEDS);
  leds[pos] += color;
}

void efectoCalma(CRGB color) {
  uint8_t brightness = beatsin8(10, 20, 255);
  fill_solid(leds, NUM_LEDS, color);
  FastLED.setBrightness(brightness);
}

void efectoTriste(CRGB color) {
  static uint16_t noisePos = 0;
  noisePos += 1; // movimiento lento

  fadeLightBy(leds, NUM_LEDS, 40); // desvanecido más fuerte 

  for (int i = 0; i < NUM_LEDS; i++) {
    uint8_t noise = inoise8(i * 50, noisePos);

    // brillo más bajo
    uint8_t bri = map(noise, 0, 255, 20, 90);

    // base nube
    CRGB cloud = ColorFromPalette(CloudColors_p, noise);

    // AHORA MANDA EL COLOR DEL TAG
    CRGB mixed = blend(cloud, color, 160);

    mixed.nscale8(bri);
    leds[i] = mixed;
  }

  FastLED.setBrightness(100); // brillo global más bajo
}

void efectoFeliz(CRGB color) {
  static int pos = 0;
  static int dir = 1;
  fadeToBlackBy(leds, NUM_LEDS, 25);
  leds[pos] = color;
  pos += dir;
  if (pos <= 0 || pos >= NUM_LEDS - 1) dir = -dir;
}

// ---------- APLICAR EFECTO ----------------------
void aplicaEfecto() {
  CRGB colorRecibido = CRGB(data.r, data.g, data.b);

  switch (data.efecto) {
    case 0:
      efectoSolido(colorRecibido);
      break;
    case 1:
      efectoRabia(colorRecibido);
      break;
    case 2:
      efectoCalma(colorRecibido);
      break;
    case 3:
      efectoTriste(colorRecibido);
      break;
    case 4:
      efectoFeliz(colorRecibido);
      break;
    default:
      efectoSolido(colorRecibido);
      break;
  }
}

// -------- SETUP ------------------------
void setup() {
  Serial.begin(115200);

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(150);
  FastLED.clear();
  FastLED.show();

  WiFi.mode(WIFI_STA); //comunicación con 
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  Serial.println("ESP2 lista (FastLED)");
}

// ----- LOOP ---------------------
void loop() {
  if (data.colorColocado && data.emocionColocado) {
    aplicaEfecto();
  } else {
    FastLED.clear();
  }

  FastLED.show();
  delay(20);
}
