#include <LoopCounter.h>

LoopCounter::LoopCounter(int counter, MotionNode* node)
{
    this->counter = counter;
    this->node = node;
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
    counter = 0;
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
