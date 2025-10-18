#include <SSD1306Wire.h>

#define POT A0

SSD1306Wire lcd(0x3c, SDA, SCL);

void setup() {
  lcd.init();
  lcd.flipScreenVertically();
  lcd.setFont(ArialMT_Plain_16); // switch to big font
}

void loop() {
  int value = analogRead(POT)/32;
  lcd.clear();
  lcd.drawString(0, 0, String(value));
  lcd.fillCircle(64,32,value);
  lcd.display();
}
