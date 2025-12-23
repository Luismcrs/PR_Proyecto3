#include <esp_now.h>
#include <WiFi.h>
#include <SPI.h>
#include <Adafruit_PN532.h>

// --- SPI ---------------------
#define CS_COLOR    5
#define CS_EMOTION 4
#define SPI_SCK    18
#define SPI_MISO   19
#define SPI_MOSI   23

Adafruit_PN532 nfcColor(CS_COLOR);
Adafruit_PN532 nfcEmocion(CS_EMOTION);

// --- DATOS ---------------------
typedef struct {
  bool colorColocado;
  bool emocionColocado;
  uint8_t r, g, b;
  uint8_t efecto;
} TagData;

TagData tagData;

// --- MAC ESP2 -------------------------
uint8_t esp2Address[] = {0xA8,0x42,0xE3,0x45,0x38,0x4C};

// --- ESP-NOW --------------------------
void sendTagData() {
  esp_now_send(esp2Address, (uint8_t*)&tagData, sizeof(tagData));
}

// ---- LECTURA TAG COLOR ---------------
void leeTagColor() {
  uint8_t uid[7], uidLength;
  uint8_t data[4];

  if (nfcColor.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 1000)) { //tiempo de lectura, espera 1 seg antes de apagar si no hay tarjeta
    if (nfcColor.ntag2xx_ReadPage(4, data) && data[0] == 0x01) { //si es tipo color
      tagData.colorColocado = true;
      tagData.r = data[1];
      tagData.g = data[2];
      tagData.b = data[3];
      return;
    }
  }
  tagData.colorColocado = false;
}

// ---- LECTURA TAG EMOCIÓN ---------------
void leeTagEmocion() {
  uint8_t uid[7], uidLength;
  uint8_t data[4];

  if (nfcEmocion.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 1000)) { //tiempo de lectura, espera 1 seg antes de apagar si no hay tarjeta
    if (nfcEmocion.ntag2xx_ReadPage(4, data) && data[0] == 0x02) { //si es tipo emocion
      tagData.emocionColocado = true;
      tagData.efecto = data[1];
      return;
    }
  }
  tagData.emocionColocado = false;
}

// --- SETUP -------------------------
void setup() {
  Serial.begin(115200);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

  nfcColor.begin();
  nfcEmocion.begin();
  nfcColor.SAMConfig();
  nfcEmocion.SAMConfig();

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, esp2Address, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("CAJA NFC lista");
}

// --- LOOP ------------------------
void loop() {
  leeTagColor();
  leeTagEmocion();
  sendTagData(); //envia a la 2a ESP via ESP-NOW
  delay(100);
}
