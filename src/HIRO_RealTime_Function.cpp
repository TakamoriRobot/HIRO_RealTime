/*
 * File Name: HIRO_RealTime_Functions.cpp
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the function declarations for the HIRO_RealTime_Functions library, which provides real-time control and movement functions for the H.I.R.O. Model TR-01-A robotics platform.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */


#ifndef HIRO_RealTime_Functions_h
#define HIRO_RealTime_Functions_h
#ifdef __FREERTOS
    #include <FreeRTOS.h>
    #include <task.h>
#endif

#include <Arduino.h>
#include <Servo.h>
#include <HIRO.h>



int angleToPulse(int angle); //Converts an angle to a pulse width for the servo. 0 degrees = 544, 180 degrees = 2400
bool rtMove(Servo &servo, int target, int increment); //Moves a target servo a towards a target angle by an increment. Keep calling function to keep incrementing. Returns true when target reached
void hiroDelay(uint32_t ms);
bool subMovement(HIRO &hiro, Servo *servo[], int target[], int increment[], int mods[], int numServos);


#endif

#include <Arduino.h>
#include <Servo.h>
#include <HIRO.h>
#include <HIRO_RealTime_Functions.h>
#include <MotionNode.h>
#ifdef __FREERTOS
    #include <FreeRTOS.h>
    #include <task.h>
#endif

bool rtMove(Servo &servo, int target, int increment){ 
  // @brief Increments the servo towards a target.
  // @param Servo &servo: The servo to move.
  // @param int target: The target angle.
  // @param int increment: The amount to increment the servo by.
  // @return bool: True if the servo has reached its target, false otherwise.

  bool isDone = false; //If the servo hasn't reached its location isDone is false. 
  int current = servo.readMicroseconds(); //reads the servo's current position.
  target = angleToPulse(target); //Converts the target angle to a pulse width for the servo.
  
  if(target == current){ // If target is equal to current, then return true because the angle has been reached.
    return true;
  }

  if(target <= 544){ //If the target is less than zero set target to zero.
    target = 544;
  }

  if(target >= 2400){ // If the target angle is greater than 180 degrees set target to 180 degrees.
    target = 2400;
  }

  if(target < current){ //If target is less than the current angle, decrement
    increment = -increment;
  }
  
  if(abs(target - current) <= abs(increment)){ //If the servo value is within the increment of the target, set servo angle to target
    servo.writeMicroseconds(target);
    return true;
  }else{
    if(current + increment > 2400){
      servo.writeMicroseconds(2400);
      return false;
    }else if(current + increment < 544){
      servo.writeMicroseconds(544);
      return false;
    }else{
      int angle = current + increment;
      servo.writeMicroseconds(angle);
      hiroDelay(1);
      return false;
    }
  }
}


int angleToPulse(int angle) { // Turns degrees into microsecond pulse witdth for servos
    return map(angle, 0, 180, 544, 2400);
}

bool subMovement(HIRO &hiro, Servo *servo[], int target[], int increment[], int mods[], int numServos) {
    bool allDone = true;
    for (int i = 0; i < numServos; i++) {
        bool rtMoveBool = rtMove(*servo[i], target[i] + mods[i], increment[i]);
        allDone = allDone && rtMoveBool;
         
    }
    return allDone;
}



inline void hiroDelay(uint32_t ms) {
#ifdef __FREERTOS
    if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING) {
        vTaskDelay(ms / portTICK_PERIOD_MS);
        return;
    }
#endif

    // Non‑RTOS fallback
    delay(ms);
}