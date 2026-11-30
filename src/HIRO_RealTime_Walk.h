/*
 * File Name: HIRO_RealTime_Walk.h
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the function declarations for the HIRO_RealTime_Walk library, which provides real-time interruptable 
 * control and movement functions for the H.I.R.O. Model TR-01-A robotics platform.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */


#ifndef HIRO_RealTime_Walk_h
#define HIRO_RealTime_Walk_h


#include <HIRO_RealTime_Functions.h>
#include <HIRO_RealTime_Walk.h>
#include <HIRO_Functions.h>
#include <MotionNode.h>
#include <HIRO.h>


bool neutralStanceRT(HIRO &hiro);

/*
* HIRO Walk Section 1 Sub 1: HIRO Forwards and Backwards Mobility - Main Functions
*/

void walkForwardRT(HIRO &hiro,int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);
void walkBackwardRT(HIRO &hiro,int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);

/*
 * HIRO Walk Section 1 Sub 2: HIRO Forwards and Backwards Mobility - Supporting Functions
 */
bool rightStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);
bool leftStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);
bool rightStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);
bool leftStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode* phaseNode);
bool raise_RFL_LBLRT(HIRO & hiro, int step, int speed);
bool raise_LFL_RBLRT(HIRO &hiro, int step, int speed);
bool lower_LFL_RBLRT(HIRO &hiro, int stance, int speed);
bool lower_RFL_LBLRT(HIRO &hiro, int stance, int speed);
bool swingForward_RFL_LBLRT(HIRO &hiro, int stride, int speed, int trim);
bool swingForward_LFL_RBLRT(HIRO &hiro,int stride, int speed, int trim);


/*
 *HIRO Walk Section 2 Sub 1: HIRO Clockwise and Couterclockwise Mobility - Main Functions
 */
void rotateCounterClockwiseRT(HIRO &hiro, int stance, int step, int stride, int speed, MotionNode *phaseNode);
void rotateClockwiseRT(HIRO &hiro, int stance, int step, int stride, int speed, MotionNode *phaseNode);

/*
* HIRO Walk Section 2 Sub 2: HIRO Clockwise and Couterclockwise Mobility - Supporting Functions
*/

bool counterClockwiseTwist_RFL_LBLRT(HIRO &hiro, int stride, int speed);
bool counterClockwiseTwist_LFL_RBLRT(HIRO &hiro, int stride, int speed);



#endif