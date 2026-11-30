/*
 * File Name: MotionNode.cpp
 * Description: Library for real-time control and movement for H.I.R.O. Model TR-01-A  Unit by Takamori Robot
 * File Description: This file contains the implementation for the MotionNode class, which is used to represent a node in a motion sequence.
 * The MotionNode class is used to track the current step in a motion sequence so a looping motion can remember where it left off and continue.
 * Author: Joseph Casebeer, Takamori Robot
 * Date Created: November 30th 2026.
 * Website: https://www.takamorirobot.com
 */


#include <MotionNode.h>

MotionNode::MotionNode(int step)
{   
    this->step = step;
    this->nextNode = nullptr;
}

MotionNode* MotionNode::getNextNode()
{
    return this->nextNode;
}
MotionNode::~MotionNode()
{

}

void MotionNode::setNextNode(MotionNode* next)
{
    this->nextNode = next;
}

void MotionNode::setStep(int step)
{
    this->step = step;
}

int MotionNode::getStep()
{
    return this->step;
}

void MotionNode::detachBody(){
    while(this->nextNode != nullptr){
        MotionNode* temp = this->nextNode;
        this->nextNode = this->nextNode->nextNode;
        delete temp;
    }
}
