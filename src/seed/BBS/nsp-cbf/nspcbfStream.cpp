/* 
 * Author: RC
 *
 * First created: 9-feb-2024 (SEED 7.0)
 * 
 */

#include "nspcbfStream.h"

using namespace seed; //this is not needed to compile, but most IDEs require it


// REGISTER this behavior into the Behavior-based System (BBS).
//  This is a 2 steps process...

// 1. PROVIDE a unique name to this behavior
//  the behavior will be identified by this name
std::string NsPCBFBehavior::behavior_name = "nspcbfStream";

// 2. ADD this behavior (identified by the behavior_name) to the BBS for possible activation
bool NsPCBFBehavior::registered = BehaviorBasedSystem::add(behavior_name,&TemplateBehavior::create);

// ...now your behavior has been registered, you may recall it by loading
//  a predicate in the form "<behavior_name>(<Arg1>, <Arg2>, ..., <ArgN>)" to the WM



// DEFINE the code of this behavior.
//  This is a 6 steps process...

// 1. DEFINE the constructor for this beahvior, it will be executed when this behavior is recalled.
//
//      instance: is the string containing the predicate that has been used to invoke ths behavior.
//                NOTE: if no paramaters (i.e., further args) are given then instance == behavior_name
NsPCBFBehavior::NsPCBFBehavior(std::string instance){
    // please set the instance before anything else
    setInstance(instance);

    // write CUSTOM construction code here...
    std::cout<<arg(0)<<": Constructor() executed "<<std::endl;
}

// 2. DEFINE the create function.
//  this function MUST return the reference to the currente behavior.
Behavior *NsPCBFBehavior::create(std::string instance){
    return new NsPCBFBehavior(instance);
}


// now let's implement the CUSTOM core of our behavior (virtual functions).

// 3. DEFINE the start function.
//  this function executed only once at the beginning of the execution
void NsPCBFBehavior::start(){
    // write CUSTOM code here...
    std::cout<<arg(0)<<": start() executed "<<std::endl;
}

// 4. DEFINE the perceptualSchema.
//  this function is executed at the specified frequency.
//      If TRUE is returned, the motorSchema may be executed
bool NsPCBFBehavior::perceptualSchema(){
    changed = false;
    std::vector<ECBF> new_stack;
    wm_lock();

    //build stack
    new_stack = search_active_cbf_actions();

    wm_unlock();

    sort(new_stack.begin(); new_stack.end());

    if(stack_changed(new_stack)){
        current_stack = new_stack;
        changed = true;
    }

    return true;
}

// 5. DEFINE the motorSchema.
//  this function is executed at the specified frequency (+ delay of perceptualSchema), 
//  but only if: 
//      - the perceptualSchema returns true
//      - all releasers along the WM branch are true
//      - all goals along the WM branch are false
//  if these conditions are not satisfied, only perceptualSchema is executed.
void NsPCBFBehavior::motorSchema(){
    // write CUSTOM code here...
    std::cout<<arg(0)<<": motorSchema() executed "<<std::endl;

    if(changed){
        //publish new stack
        std::cout<<"current stack:"<<std::endl;
        for(auto c: current_stack){
            std::cout<<" "<<c.name<<" - "<<c.emphasis<<std::endl;
        }
    }
}

// 6. DEFINE the exit function.
//  this function executed only once at the end of the execution
void NsPCBFBehavior::exit(){
    // write CUSTOM code here...
    std::cout<<arg(0)<<": exit() executed "<<std::endl;
}


std::vector<ECBF> NsPCBFBehavior::search_active_cbf_actions(std::string cbf_act_name = "cbf"){
    std::vector<ECBF> out_stack;
    std::vector<WM_node *> candidates = WM->getNodesByName(cbf_act_name);
    for(auto i=0; i<candidates.size(); i++){
        if(candidates[i]->isBranchReleased()){
            //first param of cbf node is the id/name of the associated cbf
            ECBF cbf(instance2vector(candidates[i])[1], candidates[i]->emphasis());
            out_stack.push_back(cbf);
        }
    }
    return out_stack;
}


bool NsPCBFBehavior::stack_changed(std::vector<ECBF> new_stack){
    if(new_stack.size() != current_stack.size())
        return false;
    
    for(auto i=0; i<current_stack.size(); i++){
        if(current_stack[i].name != new_stack[i].name)
            return true;
    }
    return false;
}

// ...enjoy