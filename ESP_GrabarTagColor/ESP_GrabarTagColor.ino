#include <SPI.h>
#include <Adafruit_PN532.h>

#define PN532_SS 5
#define SPI_SCK 18
#define SPI_MISO 19
#define SPI_MOSI 23

Adafruit_PN532 nfc(PN532_SS);

// -----  Graba COLOR ------
uint8_t COLOR_R = 216;
uint8_t COLOR_G = 147;
uint8_t COLOR_B = 0;

void setup() {
  Serial.begin(115200);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

  nfc.begin();
  nfc.SAMConfig();

  Serial.println("--- GRABADOR TAG COLOR ---");
  Serial.println("Acerca un tag COLOR NTAG215...");
}

void loop() {
  uint8_t uid[7];
  uint8_t uidLength;

  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 500)) {
    Serial.println("Tag detectado");

    uint8_t data[4] = {
      0x01,        // Tipo COLOR
      COLOR_R,
      COLOR_G,
      COLOR_B
    };

    if (nfc.ntag2xx_WritePage(4, data)) {
      Serial.print("COLOR escrito: ");
      Serial.print(COLOR_R); Serial.print(", ");
      Serial.print(COLOR_G); Serial.print(", ");
      Serial.println(COLOR_B);
    } else {
      Serial.println("Error escribiendo el tag!!!!!!!");
    }

    delay(2000);
  }
}
