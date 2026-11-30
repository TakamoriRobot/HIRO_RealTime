/*
 * File Name: HIRO_RealTime_Functions.h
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