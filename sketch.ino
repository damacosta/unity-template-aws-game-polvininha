#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
// Inicializa o display OLED no endereço padrão I2C (0x3C)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int BTN_UP    = 26;
const int BTN_DOWN  = 25;
const int BTN_LEFT  = 33;
const int BTN_RIGHT = 32;

// Memória de estado para evitar "spam" no Serial
bool prevUp = HIGH, prevDown = HIGH, prevLeft = HIGH, prevRight = HIGH;

// Rosto atual exibido na tela
char currentEmotion = 'I'; // 'I' = Idle (Parado/Neutro)

void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  // Inicia o display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Falha ao iniciar o OLED"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextColor(WHITE);
  drawEmotion('I'); // Desenha a carinha inicial
}

void loop() {
  // 1. LÊ OS BOTÕES E ENVIA PARA O JOGO (Unity)
  bool currUp = digitalRead(BTN_UP);
  bool currDown = digitalRead(BTN_DOWN);
  bool currLeft = digitalRead(BTN_LEFT);
  bool currRight = digitalRead(BTN_RIGHT);

  if (prevUp == HIGH && currUp == LOW) { Serial.println("U"); }
  if (prevDown == HIGH && currDown == LOW) { Serial.println("D"); }
  if (prevLeft == HIGH && currLeft == LOW) { Serial.println("L"); }
  if (prevRight == HIGH && currRight == LOW) { Serial.println("R"); }

  prevUp = currUp; prevDown = currDown; 
  prevLeft = currLeft; prevRight = currRight;

  // 2. LÊ AS REAÇÕES VINDAS DO JOGO (Unity)
  if (Serial.available() > 0) {
    char event = Serial.read();
    
    // Filtra quebras de linha que o C# pode enviar sem querer
    if (event == 'I' || event == 'T' || event == 'D') {
      drawEmotion(event);
    }
  }

  delay(20);
}

// 3. FUNÇÃO PARA DESENHAR AS REAÇÕES NO OLED
void drawEmotion(char emotion) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 25);

  if (emotion == 'I') {
    // Idle (Neutro)
    display.print("(O _ O)"); 
  } 
  else if (emotion == 'T') {
    // Achou Tesouro (Feliz)
    display.print("(^ u ^)"); 
  } 
  else if (emotion == 'D') {
    // Bateu/Quebrou algo (Assustado ou Machucado)
    display.print("(> _ <)"); 
  }

  display.display();
}