/* 
 * Author: RC
 *
 * First created: 9-feb-2024 (SEED 7.0)
 * 
 */

#include "seq.h"

using namespace seed; //this is not needed to compile, but most IDEs require it

//bonus of emphasis for sequential behaviors
#define SEED_SEQUENTIAL_BONUS 2.0


// REGISTER this behavior into the Behavior-based System (BBS).
//  This is a 2 steps process...

// 1. PROVIDE a unique name to this behavior
//  the behavior will be identified by this name
std::string SeqBehavior::behavior_name = "seq";

// 2. ADD this behavior (identified by the behavior_name) to the BBS for possible activation
bool SeqBehavior::registered = BehaviorBasedSystem::add(behavior_name,&SeqBehavior::create);

// ...now your behavior has been registered, you may recall it by loading
//  a predicate in the form "<behavior_name>(<Arg1>, <Arg2>, ..., <ArgN>)" to the WM



// DEFINE the code of this behavior.
//  This is a 6 steps process...

// 1. DEFINE the constructor for this beahvior, it will be executed when this behavior is recalled.
//
//      instance: is the string containing the predicate that has been used to invoke ths behavior.
//                NOTE: if no paramaters (i.e., further args) are given then instance == behavior_name
SeqBehavior::SeqBehavior(std::string instance){
    // please set the instance before anything else
    setInstance(instance);

    // write CUSTOM construction code here...
    std::cout<<arg(0)<<": Constructor() executed "<<std::endl;

    sequence_step = 0;
}

// 2. DEFINE the create function.
//  this function MUST return the reference to the currente behavior.
Behavior *SeqBehavior::create(std::string instance){
    return new SeqBehavior(instance);
}


// now let's implement the CUSTOM core of our behavior (virtual functions).

// 3. DEFINE the start function.
//  this function executed only once at the beginning of the execution
void SeqBehavior::start(){
    // write CUSTOM code here...
    std::cout<<arg(0)<<": sequence to be monitored: "<<std::endl;

/*  
    // get list by argument
    //convert prolog-list into vector of tasks
    std::string to_instance = arg(1);
    std::replace( to_instance.begin(), to_instance.begin()+1, '[', '(');
    std::replace( to_instance.end()-1, to_instance.end(), ']', ')');
    task_list = instance2vector(to_instance);
    task_list.erase(task_list.begin());

    wm_lock();
    me = WM->getNodesByInstance(this->getInstance())[0];
    for(size_t i=0; i<task_list.size(); i++){
        std::cout<<"\t adding task-"<<i<<": "<<task_list[i]<<std::endl;
        WM_node *new_son = me->addSon(task_list[i]);
        new_son->goal.push_back(task_list[i]+".seq");
    }
    wm_unlock();
*/

    // get list by sons
    wm_lock();
    me = WM->getNodesByInstance(this->getInstance())[0];
    //set contribution to the initial node
    if(me->son.size() != 0 )
        me->son[sequence_step]->setContribution(this->getInstance(), SEED_SEQUENTIAL_BONUS);
        
    //for(size_t i=0; i<me->son.size(); i++){
    //    task_list.push_back(me->son[i]->instance);
    //    std::cout<<"\t initializing task-"<<i<<": "<<task_list[i]<<std::endl;
    //    seq_goal_list.push_back(this->getInstance()+".step"+std::to_string(i));
    //    // NOTE: when in a sequence the goal is overwritten!
    //    me->son[i]->goal.clear();
    //    me->son[i]->goal.push_back(seq_goal_list[i]);
    //}
    wm_unlock();
}

// 4. DEFINE the perceptualSchema.
//  this function is executed at the specified frequency.
//      If TRUE is returned, the motorSchema may be executed
bool SeqBehavior::perceptualSchema(){
    // write CUSTOM code here...
    //std::cout<<arg(0)<<": perceptualSchema() executed "<<std::endl;

    // OLD SOFT SEQUENCE (goal-based)
    //SOFT SEQUENCE here we update seq_goals of sons depending on the sequence's releasers!
    //      DEF: the sequential_goal of a node i in the sequence is true iff. there is
    //      at least one node j in the sequence, with j>i, that is released. 
    // bool is_accomplished = false;
    // wm_lock();
    // for(int i=me->son.size()-1; i>=0; i--){

    //     std::string sequential_goal = this->getInstance()+".step"+std::to_string(i);
    //     // NOTE: when in a sequence the goal is overwritten!
    //     me->son[i]->goal.clear();
    //     me->son[i]->goal.push_back(sequential_goal);

    //     if(is_accomplished){
    //         wmv_set<double>(sequential_goal,1.0);
    //     }
    //     else{
    //         wmv_set<double>(sequential_goal,0.0);
    //         if(me->son[i]->releaserStatus()){
    //             is_accomplished = true;
    //         }
    //     }
    // }
    // wm_unlock();

    // NEW SOFT SEQUENCE (emphasis-based)
    //SOFT SEQUENCE here we update seq_goals of sons depending on the sequence's releasers!
    //      DEF: the sequential_goal of a node i in the sequence is true iff. there is
    //      at least one node j in the sequence, with j>i, that is released. 
    wm_lock();
    //if there are still nodes to execute (sequence is not over)
    if(sequence_step<me->son.size()){
        ////chec if the current node is accomplished
        if(me->son[sequence_step]->goalStatus()){
            //remove bonus from current node
            me->son[sequence_step]->setContribution(this->getInstance(), 0.0);
            sequence_step++;
            //if sequence is not over
            if(sequence_step<me->son.size()){
                //add boonus to the new node
                me->son[sequence_step]->setContribution(this->getInstance(), SEED_SEQUENTIAL_BONUS);
            }
            else {
                wmv_set<double>(this->getInstance()+".done",1.0);
            }
        }
    }
    
    wm_unlock();



    return true;
}

// 5. DEFINE the motorSchema.
//  this function is executed at the specified frequency (+ delay of perceptualSchema), 
//  but only if: 
//      - the perceptualSchema returns true
//      - all releasers along the WM branch are true
//      - all goals along the WM branch are false
//  if these conditions are not satisfied, only perceptualSchema is executed.
void SeqBehavior::motorSchema(){
    // write CUSTOM code here...
    //std::cout<<arg(0)<<": motorSchema() executed "<<std::endl;
}

// 6. DEFINE the exit function.
//  this function executed only once at the end of the execution
void SeqBehavior::exit(){
    // write CUSTOM code here...
    std::cout<<arg(0)<<": exit() executed "<<std::endl;

    wm_lock();
    wmv_set<double>(this->getInstance()+".done",0.0);
    wm_unlock();
}

// ...enjoy