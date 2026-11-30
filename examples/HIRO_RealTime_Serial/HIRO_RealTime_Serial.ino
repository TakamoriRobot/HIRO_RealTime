/*
 * File Name: HIRO_RealTime_Serial.h
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This example allows the user to control H.I.R.O. by sending numbers 0-4 through the Serial Monitor and interrupt H.I.R.O. motions in RealTime
 * all while flashing the onboard status LEDs at asynchronous timings.  
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */

#include <HIRO.h>
#include <HIRO_Motion.h>
#include <HIRO_RealTime.h>
#include <FreeRTOS.h>
#include <task.h>
#include <map>



HIRO hiro; // Declare an intance of HIRO.



void setup() {
  hiro.begin();
  //hiro.genZeroBegin(); Uncomment this line and comment the line above if you are using H.I.R.O. Gen Zero Edition.
  Serial.begin(9600);// put your setup code here, to run once:
  hiro.begin();
  pinMode(LED_BUILTIN, OUTPUT);
  TaskHandle_t hiroMotionTask;
  TaskHandle_t ledFlashTask;
  TaskHandle_t picoFlashTask;
  xTaskCreate(hiroMotion, "HIRO Motion", 2048, nullptr, 1, &hiroMotionTask);
  xTaskCreate(flashStatusLED, "Flash Status LED", 2048, nullptr, 2, &ledFlashTask);
  xTaskCreate(flashPicoLED, "Flash Pico LED", 2048, nullptr, 2, &picoFlashTask);
  #if defined(PICO_CYW43_SUPPORTED)
  // The PicoW WiFi chip controls the LED, and only core 0 can make calls to it safely
  vTaskCoreAffinitySet(hiroMotionTask, 1 << 1);
  vTaskCoreAffinitySet(ledFlashTask, 1 << 1);
  vTaskCoreAffinitySet(ledFlashTask, 1 << 1);
  #endif
  
  neutralStance(hiro);
  rgbRandom();
  delay(50);
  while (!Serial) {
    ;  // wait for serial port to connect. Needed for native USB port only
  }
    Serial.println("Hello! My name is H.I.R.O!");
  }
 

void loop() {
  
}

void rgbRandom(){
  analogWrite(hiro.red, random(0,10));
  analogWrite(hiro.green, random(0,10));
  analogWrite(hiro.blue, random(0,10));
}
void rgbOff(){
  analogWrite(hiro.red, 0);
  analogWrite(hiro.green, 0);
  analogWrite(hiro.blue, 0);
}









