#include <SSD1306Wire.h>
SSD1306Wire lcd(0x3c, SDA, SCL);
void setup()
{
  lcd.init();
  lcd.flipScreenVertically();    // flip the screen
  lcd.clear();                   // clear screen
  lcd.setFont(ArialMT_Plain_24); // switch to big font
  String text = "00:00:00";
  lcd.drawString(0, 0, text);
  lcd.display();
}

void display_MSm(long t)
{
  // --- YOUR CODE STARTS HERE ---

  long minutes = (t / 60000) % 60;
  long seconds = (t / 1000) % 60;
  long hundrethofseconds = (t / 10) % 100;
  String text;

  if (minutes < 10){
    text += "0";
  }
  text += minutes;
  text += ":";

  if (seconds < 10){
    text += "0";
}
  text += seconds;
  text += ":";

  if (hundrethofseconds < 10){
    text += "0";
}
  text += hundrethofseconds;

  lcd.clear();
  lcd.drawString(0, 0, text);
  lcd.display();

  // --- YOUR CODE ENDS HERE ---
}
void loop()
{
  display_MSm(millis()); // print current time (in ms)
}
