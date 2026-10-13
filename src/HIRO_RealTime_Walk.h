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

void walkForward(HIRO &hiro,int stance, int step, int stride, int speed, int trim, int mods[], int phase);
void walkBackward(HIRO &hiro,int stance, int step, int stride, int speed, int trim, int mods[], int phase);

/*
 * HIRO Walk Section 1 Sub 2: HIRO Forwards and Backwards Mobility - Supporting Functions
 */
void rightStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim);
void leftStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim);
void rightStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim);
void leftStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim);
void raise_RFL_LBLRT(HIRO &hiro, int step, int speed);
void raise_LFL_RBLRT(HIRO &hiro, int step, int speed);
void lower_LFL_RBLRT(HIRO &hiro, int stance, int speed);
void lower_RFL_LBLRT(HIRO &hiro, int stance, int speed);
void swingForward_RFL_LBLRT(HIRO &hiro, int stride, int speed, int trim);
void swingForward_LFL_RBLRT(HIRO &hiro,int stride, int speed, int trim);


/*
 *HIRO Walk Section 2 Sub 1: HIRO Clockwise and Couterclockwise Mobility - Main Functions
 */
void rotateCounterClockwiseRT(HIRO &hiro,int stance, int step, int stride, int speed);
void rotateClockwiseRT(HIRO &hiro, int stance, int step, int stride, int speed);

/*
* HIRO Walk Section 2 Sub 2: HIRO Clockwise and Couterclockwise Mobility - Supporting Functions
*/

void counterClockwiseTwist_RFL_LBLRT(HIRO &hiro, int stride,int speed);
void counterClockwiseTwist_LFL_RBLRT(HIRO &hiro,int stride,int speed);



#endif