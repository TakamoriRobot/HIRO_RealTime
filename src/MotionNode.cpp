

MotionNode::MotionNode(int step)
{   
    this->step = step;
    this->nextNode = nullptr;
}

MotionNode* MotionNode::getNextNode()
{
    return this->nextNode;
}
~MotionNode::MotionNode()
{
    delete nextNode;
    delete step;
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

int MotionNode::detachBody(){
    while(this->nextNode != nullptr){
        MotionNode* temp = this->nextNode;
        this->nextNode = this->nextNode->nextNode;
        delete temp;
    }
}
