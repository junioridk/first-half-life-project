#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int buttonPin = 2;
unsigned long bestTime = 9999;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  randomSeed(analogRead(A0));

}

void showText(String line1, String line2, int size1 = 2, int size2 = 1) {
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(size1);
  display.setCursor(10,15);
  display.println(line1);
  display.setTextSize(size2);
  display.setCursor(10,45);
  display.println(line2);
  display.display();
}

void loop() {
  showText("REACTION!", "Press button to start", 2, 1);
  while (digitalRead(buttonPin)== HIGH) {delay(10); }
  delay(300);

  showText("WAIT...", "Don't press yet!", 2, 1);
  unsigned long waitTime = random(1500, 4500);
  unsigned long startWait = millis();

  while (millis() - startWait < waitTime) {
    if (digitalRead(buttonPin) == LOW) {
      showText("TOO EARLY!", "Penalty! Wait 2 s...", 2, 1);
      delay(2000);
      return;
    }
  }

  display.fillScreen(WHITE);
  display.setTextColor(BLACK);
  display.setTextSize(3);
  display.setCursor(35, 20);
  display.println("GO!");
  display.display();

  unsigned long goTime = millis();
  while (digitalRead(buttonPin) == HIGH) {}
  unsigned long reaction = millis() - goTime;

  if (reaction < bestTime) {
    bestTime = reaction;
  }

  String scoreText = String(reaction) + " ms";
  String bestText = "Best: " + String(bestTime) + " ms";
  showText(scoreText, bestText, 2, 1);

  delay(3000);
}