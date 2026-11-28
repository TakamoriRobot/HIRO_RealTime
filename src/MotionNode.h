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