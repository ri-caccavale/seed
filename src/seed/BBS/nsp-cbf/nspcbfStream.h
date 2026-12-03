#ifndef BEHAVIOR_NSPCBF_H
#define BEHAVIOR_NSPCBF_H

#include "seed.h"

#include <algorithm>

using namespace seed; //this is not needed to compile, byt most IDEs require it

class ECBF {
public:
    std::string name;
    double emphasis;

    ECBF(std::string n, double e) {
        name = n;
        emphasis = e;
    }

    // Overloading < operator
    bool operator<(const ECBF& obj) const
    {
        return emphasis < obj.emphasis;
    }
};

class NsPCBFBehavior : public Behavior {
public:
    NsPCBFBehavior(std::string instance);
    
    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();
    
    void exit();

    std::vector<ECBF> search_active_cbf_actions(std::string cbf_act_name = "cbf");

    bool stack_changed(std::vector<ECBF> new_stack);

protected:
    
    std::vector<ECBF> current_stack;
    bool changed;

    static std::string behavior_name;
    static bool registered;
    std::string msg;
};

#endif	/* BEHAVIOR_TEMPLATE_H */

