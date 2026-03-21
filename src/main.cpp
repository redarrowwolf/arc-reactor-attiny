#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 0
#define BUTTON_PIN 2
#define NUM_LEDS 19

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_RBG + NEO_KHZ800);

uint8_t mode = 0;

bool lastButtonState = HIGH;

void solidBlue() {
  for (int i=0;i<NUM_LEDS;i++)
    strip.setPixelColor(i, strip.Color(0,120,255));
  strip.show();
}

void pulseBlue() {

  static int brightness = 50;
  static int direction = 3;

  brightness += direction;

  if (brightness > 120 || brightness < 20)
    direction = -direction;

  for(int i=0;i<NUM_LEDS;i++)
    strip.setPixelColor(i, strip.Color(0,brightness/3,brightness));

  strip.show();
}

void rotateArc() {

  static int pos = 0;

  strip.clear();

  strip.setPixelColor(pos % NUM_LEDS, strip.Color(0,60,200));
  strip.setPixelColor((pos+1)%NUM_LEDS, strip.Color(0,20,80));

  strip.show();

  pos++;
  delay(50);
}

void checkButton() {

  bool reading = digitalRead(BUTTON_PIN);

  if(reading == LOW && lastButtonState == HIGH){
      mode++;
      if(mode>2) mode=0;
      delay(250);
  }

  lastButtonState = reading;
}

void setup() {

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  strip.begin();
  strip.clear();
  strip.show();

  strip.setBrightness(90);
}

void loop() {

  checkButton();

  if(mode==0) {
      solidBlue();
      delay(20);
  }

  if(mode==1) {
      pulseBlue();
      delay(20);
  }

  if(mode==2) {
      rotateArc();
  }

}