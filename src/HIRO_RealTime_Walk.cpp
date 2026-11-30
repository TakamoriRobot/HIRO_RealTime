/*
 * File Name: HIRO_RealTime_Walk.cpp
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the function implementations for the HIRO_RealTime_Walk library, which provides real-time interruptable 
 * control and movement functions for the H.I.R.O. Model TR-01-A robotics platform.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */


#include <HIRO_RealTime_Walk.h>
#include <HIRO_RealTime_Functions.h>
#include <HIRO.h>
#include <HIRO_Functions.h>
#include <MotionNode.h>

bool neutralStanceRT(HIRO &hiro)
{
    //@brief This function sets H.I.R.O. to a neutral standing stance
    // @param HIRO &hiro: H.I.R.O. object.

    Servo *servos[] = {&hiro.rfs, &hiro.rfl, &hiro.rbs, &hiro.rbl, &hiro.lfs, &hiro.lfl, &hiro.lbs, &hiro.lbl};
    int targetAngles[] = {90, 0, 90, 0, 90, 180, 90, 180};
    int increments[] = {8, 8, 8, 8, 8, 8, 8, 8};
    int mods[] = {0, 0, 0, 0, 0, 0, 0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 8);
}

/*
HIRO Walk Section 1 Sub 1: HIRO Forwards and Backwards Mobility - Main Functions
*/

void walkForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{
    //@brief This function makes H.I.R.O. walk forward using a dynamic gait.
    //@param HIRO &hiro: H.I.R.O. object.
    //@param stance: beginning feet angle..
    //@param step: leg angle change when taking a step.
    //@param stride: shoulder angle change when taking a step.
    //@param speed: leg speed.
    //@param trim: Trim adjustment in the walk to adjust for any left or right variance
    //@param phaseNode: MotionNode linkedList node object to track the current phase of the walk cycle.
    if (phaseNode->getNextNode() == nullptr)
    {
        phaseNode->setNextNode(new MotionNode(0));
    }
    bool phaseDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = rightStepForwardRT(hiro, stance, step, stride, speed, trim, phaseNode->getNextNode());
        break;
    case 1:
        phaseDone = leftStepForwardRT(hiro, stance, step, stride, speed, trim, phaseNode->getNextNode());
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 2);
    }
}

void walkBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{
    //@brief This function makes H.I.R.O. walk backward using a dynamic gait.
    //@param HIRO &hiro: H.I.R.O. object.
    //@param stance: beginning feet angle..
    //@param step: leg angle change when taking a step.
    //@param stride: shoulder angle change when taking a step.
    //@param speed: leg speed.
    //@param trim: Trim adjustment in the walk to adjust for any left or right variance
    //@param phaseNode: MotionNode linkedList node object to track the current phase of the walk cycle.
   

    if (phaseNode->getNextNode() == nullptr)
    {
        phaseNode->setNextNode(new MotionNode(0));
    }
    bool phaseDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = rightStepBackwardRT(hiro, stance, step, stride, speed, trim, phaseNode->getNextNode());
        break;
    case 1:
        phaseDone = leftStepBackwardRT(hiro, stance, step, stride, speed, trim, phaseNode->getNextNode());
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 2);
    }
}
/*
HIRO Walk Section 1 Sub 2: HIRO Forwards and Backwards Mobility - Supporting Functions
*/

bool rightStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{

    bool phaseDone = false;
    bool subMoveDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = raise_RFL_LBLRT(hiro, step, speed);
        subMoveDone = false;
        break;
    case 1:
        phaseDone = swingForward_RFL_LBLRT(hiro, stride, speed, trim);
        subMoveDone = false;
        break;
    case 2:
        phaseDone = lower_RFL_LBLRT(hiro, stance, speed);
        subMoveDone = true;
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 3);
    }
    return phaseDone && subMoveDone;
}

bool leftStepForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{

    bool phaseDone = false;
    bool subMoveDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = raise_LFL_RBLRT(hiro, step, speed);
        subMoveDone = false;
        break;
    case 1:
        phaseDone = swingForward_LFL_RBLRT(hiro, stride, speed, trim);
        subMoveDone = false;
        break;
    case 2:
        phaseDone = lower_LFL_RBLRT(hiro, stance, speed);
        subMoveDone = true;
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 3);
    }
    return phaseDone && subMoveDone;
}

bool rightStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{
    bool phaseDone = false;
    bool subMoveDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = raise_RFL_LBLRT(hiro, step, speed);
        subMoveDone = false;
        break;
    case 1:
        phaseDone = swingForward_LFL_RBLRT(hiro, stride, speed, trim);
        subMoveDone = false;
        break;
    case 2:
        phaseDone = lower_RFL_LBLRT(hiro, stance, speed);
        subMoveDone = true;
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 3);
    }
    return phaseDone && subMoveDone;
}

bool leftStepBackwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, MotionNode *phaseNode)
{

    bool phaseDone = false;
    bool subMoveDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        phaseDone = raise_LFL_RBLRT(hiro, step, speed);
        subMoveDone = false;
        break;
    case 1:
        phaseDone = swingForward_RFL_LBLRT(hiro, stride, speed, trim);
        subMoveDone = false;
        break;
    case 2:
        phaseDone = lower_LFL_RBLRT(hiro, stance, speed);
        subMoveDone = true;
        break;
    default:
        break;
    }
    if (phaseDone)
    {
        phaseNode->setStep((phaseNode->getStep() + 1) % 3);
    }
    return phaseDone && subMoveDone;
}

bool raise_RFL_LBLRT(HIRO &hiro, int step, int speed)
{
    Servo *servos[] = {&hiro.rfl, &hiro.lbl};
    int targetAngles[] = {90 - step, 90 + step};
    int increments[] = {speed, speed};
    int mods[] = {0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 2);
}

bool raise_LFL_RBLRT(HIRO &hiro, int step, int speed)
{
    Servo *servos[] = {&hiro.lfl, &hiro.rbl};
    int targetAngles[] = {90 + step, 90 - step};
    int increments[] = {speed, speed};
    int mods[] = {0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 2);
}

bool lower_RFL_LBLRT(HIRO &hiro, int stance, int speed)
{
    Servo *servos[] = {&hiro.rfl, &hiro.lbl};
    int targetAngles[] = {0 + stance, 180 - stance};
    int increments[] = {speed, speed};
    int mods[] = {0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 2);
}

bool lower_LFL_RBLRT(HIRO &hiro, int stance, int speed)
{
    Servo *servos[] = {&hiro.lfl, &hiro.rbl};
    int targetAngles[] = {180 - stance, 0 + stance};
    int increments[] = {speed, speed};
    int mods[] = {0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 2);
}

bool swingForward_RFL_LBLRT(HIRO &hiro, int stride, int speed, int trim)
{
    Servo *servos[] = {&hiro.rfs, &hiro.lbs, &hiro.lfs, &hiro.rbs};
    int targetAngles[] = {90 + stride + trim, 90 - stride + trim, 90 + stride + trim, 90 - stride + trim};
    int increments[] = {speed, speed, speed, speed};
    int mods[] = {0, 0, 0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 4);
}

bool swingForward_LFL_RBLRT(HIRO &hiro, int stride, int speed, int trim)
{
    Servo *servos[] = {&hiro.rfs, &hiro.lbs, &hiro.lfs, &hiro.rbs};
    int targetAngles[] = {90 - stride + trim, 90 + stride + trim, 90 - stride + trim, 90 + stride + trim};
    int increments[] = {speed, speed, speed, speed};
    int mods[] = {0, 0, 0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 4);
}

/*
HIRO Walk Section 2 Sub 1: HIRO Clockwise and Couterclockwise Mobility - Main Functions
*/

void rotateCounterClockwiseRT(HIRO &hiro, int stance, int step, int stride, int speed, MotionNode *phaseNode)
{
    if (phaseNode->getNextNode() == nullptr)
    {
        phaseNode->setNextNode(new MotionNode(0));
    }

    MotionNode *subPhaseNode = phaseNode->getNextNode();
    bool phaseDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        switch (subPhaseNode->getStep())
        {
        case 0:
            phaseDone = raise_RFL_LBLRT(hiro, step, speed);
            break;
        case 1:
            phaseDone = counterClockwiseTwist_RFL_LBLRT(hiro, stride, speed);
            break;
        case 2:
            phaseDone = lower_RFL_LBLRT(hiro, stance, speed);
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (subPhaseNode->getStep())
        {
        case 0:
            phaseDone = raise_LFL_RBLRT(hiro, step, speed);
            break;
        case 1:
            phaseDone = counterClockwiseTwist_LFL_RBLRT(hiro, stride, speed);
            break;
        case 2:
            phaseDone = lower_LFL_RBLRT(hiro, stance, speed);
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (phaseDone)
    {
        if (subPhaseNode->getStep() == 2)
        {
            subPhaseNode->setStep(0);
            phaseNode->setStep((phaseNode->getStep() + 1) % 2);
        }
        else
        {
            subPhaseNode->setStep(subPhaseNode->getStep() + 1);
        }
    }
}

void rotateClockwiseRT(HIRO &hiro, int stance, int step, int stride, int speed, MotionNode *phaseNode)
{
    if (phaseNode->getNextNode() == nullptr)
    {
        phaseNode->setNextNode(new MotionNode(0));
    }

    MotionNode *subPhaseNode = phaseNode->getNextNode();
    bool phaseDone = false;
    switch (phaseNode->getStep())
    {
    case 0:
        switch (subPhaseNode->getStep())
        {
        case 0:
            phaseDone = raise_RFL_LBLRT(hiro, step, speed);
            break;
        case 1:
            phaseDone = counterClockwiseTwist_LFL_RBLRT(hiro, stride, speed);
            break;
        case 2:
            phaseDone = lower_RFL_LBLRT(hiro, stance, speed);
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (subPhaseNode->getStep())
        {
        case 0:
            phaseDone = raise_LFL_RBLRT(hiro, step, speed);
            break;
        case 1:
            phaseDone = counterClockwiseTwist_RFL_LBLRT(hiro, stride, speed);
            break;
        case 2:
            phaseDone = lower_LFL_RBLRT(hiro, stance, speed);
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (phaseDone)
    {
        if (subPhaseNode->getStep() == 2)
        {
            subPhaseNode->setStep(0);
            phaseNode->setStep((phaseNode->getStep() + 1) % 2);
        }
        else
        {
            subPhaseNode->setStep(subPhaseNode->getStep() + 1);
        }
    }
}

/*
HIRO Walk Section 2 Sub 2: HIRO Clockwise and Couterclockwise Mobility - Supporting Functions
*/

bool counterClockwiseTwist_RFL_LBLRT(HIRO &hiro, int stride, int speed)
{
    Servo *servos[] = {&hiro.rfs, &hiro.lbs, &hiro.lfs, &hiro.rbs};
    int targetAngles[] = {90 + stride, 90 + stride, 90 - stride, 90 - stride};
    int increments[] = {speed, speed, speed, speed};
    int mods[] = {0, 0, 0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 4);
}

bool counterClockwiseTwist_LFL_RBLRT(HIRO &hiro, int stride, int speed)
{
    Servo *servos[] = {&hiro.rfs, &hiro.lbs, &hiro.lfs, &hiro.rbs};
    int targetAngles[] = {90 - stride, 90 - stride, 90 + stride, 90 + stride};
    int increments[] = {speed, speed, speed, speed};
    int mods[] = {0, 0, 0, 0};
    return subMovement(hiro, servos, targetAngles, increments, mods, 4);
}
