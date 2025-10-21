#include <Arduino.h>

#include <FastLED.h>

#include <MicroOscSlip.h>

#include <M5_PbHub.h>

M5_PbHub myPbHub;
MicroOscSlip<128> monOsc(&Serial);
CRGB pixelAtom;

#define MA_BROCHE_BOUTON 39


void setup()
{
  pinMode(MA_BROCHE_BOUTON, INPUT); //bouton sur arduino
  Serial.begin(115200);
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1);

  Wire.begin();
  myPbHub.begin();
  myPbHub.setPixelCount(0, 1);
}

void loop()
{
  float potentiometre = myPbHub.analogRead(uint8_t (2));
  int boutonArduino = digitalRead(MA_BROCHE_BOUTON);
  float capteur = myPbHub.analogRead(uint8_t (1));
  int key = myPbHub.digitalRead(uint8_t (0));

  monOsc.sendFloat("/light", capteur);
  monOsc.sendInt("/bouton", boutonArduino);
  monOsc.sendFloat("/angle", potentiometre);
  monOsc.sendInt("/key", key);

  int min = 100;
  int max = 256;
  int max2 = 166;
  int random1 = random(min, max);
  int random2 = random(min, max2);

  if (key == 0) {
    myPbHub.setPixelColor(0, 0, random1, random2, 0);
  } else {
    myPbHub.setPixelColor(0, 0, 0, 0, 0);
  }
  
  pixelAtom = CRGB(255, 255, 255);
  FastLED.show();
  delay(20);
}
