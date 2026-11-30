
/*
 * File Name: MotionNode.h
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the class definition for the MotionNode class, which is used to represent a node in a motion sequence.
 * The MotionNode class is used to track the current step in a motion sequence so a looping motion can remember where it left off and continue.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */

#ifndef MOTIONNODE_H
#define MOTIONNODE_H

class MotionNode
{
    private: 
        int step;
        MotionNode* nextNode;

    public:
        MotionNode(int step);
        MotionNode* getNextNode();
        void setNextNode(MotionNode* next);
        int getStep();
        void setStep(int step);
        ~MotionNode();
        void detachBody();
};

#endif