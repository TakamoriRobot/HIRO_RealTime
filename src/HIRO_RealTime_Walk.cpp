#include <HIRO_RealTime_Walk.h>
#include <HIRO_RealTime_Functions.h>
#include <HIRO.h>
#include <HIRO_Functions.h>




bool neutralStanceRT(HIRO &hiro){
  //@brief This function sets H.I.R.O. to a neutral standing stance
  // @param HIRO &hiro: H.I.R.O. object.

  Servo* servos[] = {&hiro.rfs, &hiro.rfl, &hiro.rbs, &hiro.rbl, &hiro.lfs, &hiro.lfl, &hiro.lbs, &hiro.lbl};
  int targetAngles[] = {90, 0, 90, 0, 90, 180, 90, 180};
  int increments[] = {8,8,8,8,8,8,8,8};
  int mods[] = {0, 0, 0, 0, 0, 0, 0, 0};
  return subMovement(hiro, servos, targetAngles, increments, mods, 8);
  
}



/*
HIRO Walk Section 1 Sub 1: HIRO Forwards and Backwards Mobility - Main Functions
*/

void walkForwardRT(HIRO &hiro, int stance, int step, int stride, int speed, int trim, int mods[], int phase)
{
    //@brief This function makes H.I.R.O. walk forward using a dynamic gait.
    //@param HIRO &hiro: H.I.R.O. object.
    //@param stance: beginning feet angle..
    //@param step: leg angle change when taking a step.
    //@param stride: shoulder angle change when taking a step.
    //@param speed: leg speed.
    //@param trim: Trim adjustment in the walk to adjust for any left or right variance
    switch (phase)
    {
    case 1:
        rightStepForwardRT(hiro, stance, step, stride, speed, trim, mods[], phase);
        break;
    case 2:
        leftStepForwardRT(hiro, stance, step, stride, speed, trim, mods[], phase);
        break;
    default:
        break;
    }
}

    void walkBackwardRT(HIRO & hiro, int stance, int step, int stride, int speed, int trim, int mods[], int phase)
    {
        //@brief This function makes H.I.R.O. walk backward using a dynamic gait.
        //@param HIRO &hiro: H.I.R.O. object.
        //@param stance: beginning feet angle..
        //@param step: leg angle change when taking a step.
        //@param stride: shoulder angle change when taking a step.
        //@param speed: leg speed.
        rightStepBackwardRT(hiro, stance, step, stride, speed, trim);
        leftStepBackwardRT(hiro, stance, step, stride, speed, trim);
    }
    /*
    HIRO Walk Section 1 Sub 2: HIRO Forwards and Backwards Mobility - Supporting Functions
    */

    void rightStepForwardRT(HIRO & hiro, int stance, int step, int stride, int speed, int trim)
    {
        raise_RFL_LBLRT(hiro, step, speed);
        swingForward_RFL_LBLRT(hiro, stride, speed, trim);
        lower_RFL_LBLRT(hiro, stance, speed);
    }

    void leftStepForwardRT(HIRO & hiro, int stance, int step, int stride, int speed, int trim)
    {
        raise_LFL_RBLRT(hiro, step, speed);
        swingForward_LFL_RBLRT(hiro, stride, speed, trim);
        lower_LFL_RBLRT(hiro, stance, speed);
    }

    void rightStepBackwardRT(HIRO & hiro, int stance, int step, int stride, int speed, int trim)
    {
        raise_RFL_LBLRT(hiro, step, speed);
        swingForward_LFL_RBLRT(hiro, stride, speed, trim);
        lower_RFL_LBLRT(hiro, stance, speed);
    }

    void leftStepBackwardRT(HIRO & hiro, int stance, int step, int stride, int speed, int trim)
    {
        raise_LFL_RBLRT(hiro, step, speed);
        swingForward_RFL_LBLRT(hiro, stride, speed, trim);
        lower_LFL_RBLRT(hiro, stance, speed);
    }

    void raise_RFL_LBLRT(HIRO & hiro, int step, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rflb && !lflb)
        {
            if (counter > 90)
            {
                break;
            }
            rflb = move(hiro.rfl, 90 - step, speed);
            lblb = move(hiro.lbl, 90 + step, speed);
            counter++;
        }
    }

    void raise_LFL_RBLRT(HIRO & hiro, int step, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!lflb && !rflb)
        {
            /*if(counter > 80){
              break;
            }*/
            lflb = move(hiro.lfl, 90 + step, speed);
            rblb = move(hiro.rbl, 90 - step, speed);
            counter++;
        }
    }

    void lower_RFL_LBLRT(HIRO & hiro, int stance, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rflb && !lflb)
        {
            if (counter > 90)
            {
                break;
            }
            rflb = move(hiro.rfl, 0 + stance, speed);
            lblb = move(hiro.lbl, 180 - stance, speed);
            counter++;
        }
    }

    void lower_LFL_RBLRT(HIRO & hiro, int stance, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!lflb && !rflb)
        {
            if (counter > 90)
            {
                break;
            }
            lflb = move(hiro.lfl, 180 - stance, speed);
            rblb = move(hiro.rbl, 0 + stance, speed);
            counter++;
        }
    }

    void swingForward_RFL_LBLRT(HIRO & hiro, int stride, int speed, int trim)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rfsb || !lbsb || !lfsb || !rbsb)
        {
            if (counter > 90)
            {
                break;
            }

            rfsb = move(hiro.rfs, (90 + stride + trim), speed);
            lbsb = move(hiro.lbs, (90 - stride + trim), speed);
            lfsb = move(hiro.lfs, (90 + stride + trim), speed);
            rbsb = move(hiro.rbs, (90 - stride + trim), speed);
            counter++;
        }
    }

    void swingForward_LFL_RBLRT(HIRO & hiro, int stride, int speed, int trim)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rfsb || !lbsb || !lfsb || !rbsb)
        {
            if (counter > 90)
            {
                break;
            }

            rfsb = move(hiro.rfs, (90 - stride + trim), speed);
            lbsb = move(hiro.lbs, (90 + stride + trim), speed);
            lfsb = move(hiro.lfs, (90 - stride + trim), speed);
            rbsb = move(hiro.rbs, (90 + stride + trim), speed);

            counter++;
        }
    }

    /*
    HIRO Walk Section 2 Sub 1: HIRO Clockwise and Couterclockwise Mobility - Main Functions
    */

    void rotateCounterClockwiseRT(HIRO & hiro, int stance, int step, int stride, int speed)
    {
        //@brief This function rotates H.I.R.O. counter clockwise using a dynamic gait.
        //@param stance: beginning feet angle..
        //@param step: leg angle change when taking a step.
        //@param stride: shoulder angle change when taking a step.
        //@param speed: leg speed.

        raise_RFL_LBLRT(hiro, step, speed);
        counterClockwiseTwist_RFL_LBLRT(hiro, stride, speed);
        lower_RFL_LBLRT(hiro, stance, speed);
        raise_LFL_RBLRT(hiro, step, speed);
        counterClockwiseTwist_LFL_RBLRT(hiro, stride, speed);
        lower_LFL_RBLRT(hiro, stance, speed);
    }

    void rotateClockwiseRT(HIRO & hiro, int stance, int step, int stride, int speed)
    {
        //@brief This function rotates H.I.R.O. clockwise using a dynamic gait.
        //@param stance: beginning feet angle..
        //@param step: leg angle change when taking a step.
        //@param stride: shoulder angle change when taking a step.
        //@param speed: leg speed.

        raise_RFL_LBLRT(hiro, step, speed);
        counterClockwiseTwist_LFL_RBLRT(hiro, stride, speed);
        lower_RFL_LBLRT(hiro, stance, speed);
        raise_LFL_RBLRT(hiro, step, speed);
        counterClockwiseTwist_RFL_LBLRT(hiro, stride, speed);
        lower_LFL_RBLRT(hiro, stance, speed);
    }

    /*
    HIRO Walk Section 2 Sub 2: HIRO Clockwise and Couterclockwise Mobility - Supporting Functions
    */

    void counterClockwiseTwist_RFL_LBLRT(HIRO & hiro, int stride, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rfsb || !lbsb || !lfsb || !rbsb)
        {
            if (counter > 90)
            {
                break;
            }
            rfsb = move(hiro.rfs, (90 + stride), speed);
            lbsb = move(hiro.lbs, (90 + stride), speed);
            lfsb = move(hiro.lfs, (90 - stride), speed);
            rbsb = move(hiro.rbs, (90 - stride), speed);
            counter++;
        }
    }

    void counterClockwiseTwist_LFL_RBLRT(HIRO & hiro, int stride, int speed)
    {
        bool rfsb = false;
        bool rflb = false;
        bool rbsb = false;
        bool rblb = false;
        bool lfsb = false;
        bool lflb = false;
        bool lbsb = false;
        bool lblb = false;
        int counter = 0;
        while (!rfsb || !lbsb || !lfsb || !rbsb)
        {
            if (counter > 90)
            {
                break;
            }
            rfsb = move(hiro.rfs, (90 - stride), speed);
            lbsb = move(hiro.lbs, (90 - stride), speed);
            lfsb = move(hiro.lfs, (90 + stride), speed);
            rbsb = move(hiro.rbs, (90 + stride), speed);
            counter++;
        }
    }
