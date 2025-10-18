#include <SSD1306Wire.h>

#define WIDTH 128
#define HEIGHT 64
#define MAX_FRAME_DELAY 128
#define TOUCH_THRESHOLD 25

SSD1306Wire lcd(0x3c, SDA, SCL);
int a = 10, x = 0, y = 0;
int speed = 1;
int frame_delay = MAX_FRAME_DELAY; // frame delay time
int dx = speed, dy = speed;        // speed in x and y

void animate()
{
  lcd.clear();
  // reflect upon hitting boundary
  if (x + a >= WIDTH)
    dx = -speed;
  if (x <= 0)
    dx = speed;
  if (y + a >= HEIGHT)
    dy = -speed;
  if (y <= 0)
    dy = speed;
  x += dx;
  y += dy;
  lcd.fillRect(x, y, a, a);
  lcd.display();
}

void setup()
{
  lcd.init();
  lcd.flipScreenVertically();
  lcd.clear();
  lcd.display();
  Serial.begin(115200);

  randomSeed(analogRead(A13)); // sample analog pin as random seed
  x = random(WIDTH - a);       // random starting x coordinate
  y = random(HEIGHT - a);      // random starting y coordinate
}

/* ===========================================================
 * WRITE YOUR CODE BELOW: ANY NEW CODE YOU WRITE MUST BE BELOW
 * THIS LINE. DO NOT ADD OR CHANGE CODE ABOVE THIS LINE.
 * ===========================================================
 */

bool paused = false;

// Idk if I need these but just in case theres an error imma use these as placeholders
bool prevT0 = false;
bool prevT3 = false;
bool prevT4 = false;
bool prevT5 = false;


void reverse() {
  bool currT0 = (touchRead(T0) <= TOUCH_THRESHOLD); 
  if (currT0 && !prevT0) {  
    dx = -dx;
    dy = -dy;
  }
  prevT0 = currT0; 
}

void pauseButton() {
  bool currT3 = (touchRead(T3) <= TOUCH_THRESHOLD);
  if (currT3 && !prevT3) {
    paused = !paused;
  }
  prevT3 = currT3;
}

void speedUp() {
  bool currT4 = (touchRead(T4) <= TOUCH_THRESHOLD);
  if (currT4 && !prevT4) {
    if (frame_delay > 1) {
      frame_delay /= 2;
    }
  }
  prevT4 = currT4;
}

void slowDown() {
  bool currT5 = (touchRead(T5) <= TOUCH_THRESHOLD);
  if (currT5 && !prevT5) {
    if (frame_delay < MAX_FRAME_DELAY) {
      frame_delay *= 2;
    }
  }
  prevT5 = currT5;
}

void loop() {
  reverse();
  pauseButton();
  speedUp();
  slowDown();

  if (!paused) {
    animate();
  }

  delay(frame_delay);
}