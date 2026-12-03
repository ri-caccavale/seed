#ifndef BEHAVIOR_CBF_H
#define BEHAVIOR_CBF_H

#include "seed.h"

using namespace seed; //this is not needed to compile, byt most IDEs require it

class CbfBehavior : public Behavior {
public:
    CbfBehavior(std::string instance);
    
    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();
    
    void exit();

protected:
    
    //instance of the CBF to execute (first param of cbf behavior)
    std::string cbf_instance;

    static std::string behavior_name;
    static bool registered;
    std::string msg;
};

#endif	/* BEHAVIOR_CBF_H */

