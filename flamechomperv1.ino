#include <ESP32Servo.h>
#include <Adafruit_NeoPixel.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#define SERVO_PIN 18
#define VIBRATION_PIN 23
#define LED_PIN 5
#define NUM_LEDS 16
#define DFPLAYER_RX 16
#define DFPLAYER_TX 17

Servo jawServo;
Adafruit_NeoPixel leds(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_MPU6050 mpu;

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini dfPlayer;

const int jawClosed = 20;
const int jawOpen = 80;

bool aggressiveMode = false;
unsigned long aggressiveTimer = 0;

const float throwThreshold = 18.0;
const unsigned long aggressiveDuration = 5000;

unsigned long lastJawMove = 0;

void setBlueIdle()
{
  for(int i = 0; i < NUM_LEDS; i++)
  {
    leds.setPixelColor(i, leds.Color(0, 0, 255));
  }
  leds.show();
}

void setRedAggro()
{
  for(int i = 0; i < NUM_LEDS; i++)
  {
    leds.setPixelColor(i, leds.Color(255, 0, 0));
  }
  leds.show();
}

void chompJaw()
{
  jawServo.write(jawOpen);
  delay(150);

  jawServo.write(jawClosed);
  delay(150);
}

void vibratePulse(int duration)
{
  digitalWrite(VIBRATION_PIN, HIGH);
  delay(duration);
  digitalWrite(VIBRATION_PIN, LOW);
}

void activateAggroMode()
{
  aggressiveMode = true;
  aggressiveTimer = millis();

  setRedAggro();

  dfPlayer.play(1);

  vibratePulse(400);
}
