#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

#define CE_PIN  4
#define CSN_PIN 5

RF24 radio(CE_PIN, CSN_PIN);

const uint64_t address = 0xE8E8F0F0E1LL;

struct DataPacket {
  int x_send;
  int y_send;
  int rot_send;
};

DataPacket dataSend;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

String incomingData = "";

float x = 0.0;
float y = 0.0;
float en = 0.0;
float rot = 0.0;

bool dataUpdated = false;  // flag: hanya gambar ulang OLED kalau ada data baru

void parseData(String data) {
  int firstComma = data.indexOf(',');
  int secondComma = data.indexOf(',', firstComma + 1);
  int thirdComma = data.indexOf(',', secondComma + 1);

  if (firstComma == -1 || secondComma == -1 || thirdComma == -1) {
    return; // data rusak/tidak lengkap, abaikan diam-diam (hindari flood Serial)
  }

  x = data.substring(0, firstComma).toFloat();
  y = data.substring(firstComma + 1, secondComma).toFloat();
  en = data.substring(secondComma + 1, thirdComma).toFloat();
  rot = data.substring(thirdComma + 1).toFloat();

  dataUpdated = true;
}

void readSerial() {
  // Baca SEMUA karakter yang tersedia di buffer dalam satu loop,
  // bukan cuma 1 karakter, agar buffer tidak menumpuk
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n') {
      parseData(incomingData);
      incomingData = "";
    } else if (c != '\r') {  // abaikan carriage return kalau ada
      incomingData += c;
    }
  }
}

void updateOLED() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("X: ");
  display.println(x);

  display.setCursor(0, 22);
  display.print("Y: ");
  display.println(y);

  display.setCursor(0, 44);
  display.print("ROT: ");
  display.println(rot);

  display.display();
}

unsigned long lastSend = 0.0;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    while (1) {}
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  readSerial();

  // OLED hanya digambar ulang kalau memang ada data baru yang masuk
  if (dataUpdated) {
    updateOLED();
    dataUpdated = false;
  }

  dataSend.x_send = x;
  dataSend.y_send = y;
  dataSend.rot_send = rot;

  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    if (en >= 0.0) {
      radio.write(&dataSend, sizeof(DataPacket));
    }
  }
  

  // tidak ada delay() di loop utama -> serial dibaca secepat mungkin
}