#include <SPI.h>
#include <Adafruit_PN532.h>

#define PN532_SS 4
#define SPI_SCK 18
#define SPI_MISO 19
#define SPI_MOSI 23

Adafruit_PN532 nfc(PN532_SS);

// ---------- EFECTO ---------
// 0 = Fijo
// 1 = Rabia
// 2 = Calma
// 3 = Tristeza
// 4 = Felicidad
uint8_t EFFECT_ID = 4;

void setup() {
  Serial.begin(115200);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

  nfc.begin();
  nfc.SAMConfig();

  Serial.println("=== GRABADOR TAG EMOCIÓN ===");
  Serial.println("Acerca un tag EMOCIÓN NTAG215...");
}

void loop() {
  uint8_t uid[7];
  uint8_t uidLength;

  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 500)) {
    Serial.println("Tag detectado");

    uint8_t data[4] = {
      0x02,       // TIPO EMOCIÓN
      EFFECT_ID,
      0x00,
      0x00
    };

    if (nfc.ntag2xx_WritePage(4, data)) {
      Serial.print("EFECTO escrito: ");
      Serial.println(EFFECT_ID);
    } else {
      Serial.println("Error escribiendo el tag!!!!!!!!!1");
    }

    delay(2000);
  }
}
