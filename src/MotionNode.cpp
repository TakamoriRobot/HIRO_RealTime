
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
