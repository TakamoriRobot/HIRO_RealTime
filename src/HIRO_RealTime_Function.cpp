/*
 * File Name: HIRO_Functions.cpp
 * Description: This library defines everything that 
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: December 31st 2025.
 * Website: https://www.takamorirobot.com
 * 
 * Instruction: Use move() for multiservo orchestration on a single thread. Use move to increment multiple servos in a loop givig the
 * appearance of simultaneous motion. Use executeMove() to move a single servo to a target angle.
 */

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


int angleToPulse(int angle) {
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