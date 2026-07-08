#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int BTN_UP    = 26;
const int BTN_DOWN  = 25;
const int BTN_LEFT  = 33;
const int BTN_RIGHT = 32;

bool prevUp    = HIGH;
bool prevDown  = HIGH;
bool prevLeft  = HIGH;
bool prevRight = HIGH;

char currentEmotion = 'I';

// Forward declaration — necessário no PlatformIO
void drawEmotion(char emotion);

void setup() {
  Serial.begin(115200);
  pinMode(BTN_UP,    INPUT_PULLUP);
  pinMode(BTN_DOWN,  INPUT_PULLUP);
  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Falha ao iniciar o OLED"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  drawEmotion('I');
}

void loop() {
  bool currUp    = digitalRead(BTN_UP);
  bool currDown  = digitalRead(BTN_DOWN);
  bool currLeft  = digitalRead(BTN_LEFT);
  bool currRight = digitalRead(BTN_RIGHT);

  if (prevLeft != currLeft) {
    Serial.println(currLeft == LOW ? "L1" : "L0");
  }
  if (prevRight != currRight) {
    Serial.println(currRight == LOW ? "R1" : "R0");
  }
  if (prevDown != currDown) {
    Serial.println(currDown == LOW ? "D1" : "D0");
  }
  if (prevUp == HIGH && currUp == LOW) {
    Serial.println("U");
  }

  prevUp    = currUp;
  prevDown  = currDown;
  prevLeft  = currLeft;
  prevRight = currRight;

  if (Serial.available() > 0) {
    char event = Serial.read();
    if (event == 'I' || event == 'T' || event == 'D') {
      drawEmotion(event);
    }
  }

  delay(20);
}

void drawEmotion(char emotion) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 25);

  if (emotion == 'I') {
    display.print("(O _ O)");
  } else if (emotion == 'T') {
    display.print("(^ u ^)");
  } else if (emotion == 'D') {
    display.print("(> _ <)");
  }

  display.display();
}