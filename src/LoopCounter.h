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