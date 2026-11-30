
/*
 * File Name: LoopCounter.cpp
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the implementation for the LoopCounter class, which is used to count the number of loops in a motion sequence. 
 * The LoopCounter class is used in conjunction with the MotionNode class to track the number of times a motion sequence has been executed in real-time.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */

#include <LoopCounter.h>

LoopCounter::LoopCounter(int counter, MotionNode* node)
{
    this->counter = counter;
    this->node = node;
    this->stateInitialized = false;
    this->previousState = "";
    this->firstState = "";
}

void LoopCounter::increment()
{
    counter++;
}

int LoopCounter::updateLoop()
{
    if (this->node == nullptr) {
    }

    std::string currentState = this->parseMotion(this->node);
    if (!this->stateInitialized) {
        this->firstState = currentState;
        this->previousState = currentState;
        this->stateInitialized = true;
    }

    if (currentState == this->firstState && this->previousState != this->firstState) {
        increment();
    }
    this->previousState = currentState;
    return counter;
}

int LoopCounter::getCount()
{
    return counter;
}

void LoopCounter::reset()
{
    this->counter = 0;
    this->stateInitialized = false;
    this->previousState = "";
    this->firstState = "";
}

void LoopCounter::setHeadNode(MotionNode* node)
{
    this->node = node;
}

MotionNode* LoopCounter::getHeadNode()
{
    return this->node;
}

std::string LoopCounter::parseMotion(MotionNode* node) //This function takes a MotionNode pointer and returns a string representation of the motion state.
{
    std::string motionString = this->parseMotion("", node);
    return motionString;
}

std::string LoopCounter::parseMotion(std::string motionString, MotionNode* node)
{
    if (node == nullptr) {
        return motionString;
    }

    if (!motionString.empty()) {
        motionString += ',';
    }
    motionString += std::to_string(node->getStep());
    return this->parseMotion(motionString, node->getNextNode());
}
