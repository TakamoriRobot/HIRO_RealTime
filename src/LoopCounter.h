
/*
 * File Name: LoopCounter.h
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the class definition for the LoopCounter class, which is used to count the number of loops in a motion sequence. 
 * The LoopCounter class is used in conjunction with the MotionNode class to track the number of times a motion sequence has been executed in real-time.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */
#ifndef LOOPCOUNTER_H
#define LOOPCOUNTER_H

#include <MotionNode.h>
#include <string>

class LoopCounter
{
    private:
    int counter;
    MotionNode* node;
    bool stateInitialized = false;
    std::string previousState = "";
    std::string firstState = "";
    public:
        LoopCounter(int counter, MotionNode* node);
        void increment();
        int updateLoop();
        int getCount();
        void reset();
        void setHeadNode(MotionNode* head);
        MotionNode* getHeadNode();
        std::string parseMotion(MotionNode* node);
        std::string parseMotion(std::string motionString, MotionNode* node);
};

#endif