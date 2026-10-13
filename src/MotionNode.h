#ifndef MOTIONNODE_H
#define MOTIONNODE_H

class MotionNode
{
    private: 
        int step;
        MotionNode* nextNode;

    public:
        getNextNode();
        setNextNode(MotionNode* next);
        getStep();
        setStep(int step);
        ~MotionNode::MotionNode()
}

#endif