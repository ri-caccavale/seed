#define GUI_BEHAVIOUR                 1       //include behaviour for GUI visualization (needs gtk)
#define SHOW_BEHAVIOUR                1       //include show behaviour (needs GRAPHVIZ)
#define VOCAL_BEHAVIOUR               1       //include vocal_stream behaviours (needs ESPEAK)
#define LEARN_JOY_BEHAVIOUR           0       //include learning behaviour through JOY


//seed_header provide compilation flags too
#include "seed.h"

//---include default behaviour
#include "behaviour/std_behaviours.h"
#include "behaviour/ltm_behaviours.h"
#include "behaviour/wmv_behaviours.h"
#include "behaviour/ros_behaviours.h"
#include "behaviour/test.h"
//---

//---include show behavior
#if SHOW_BEHAVIOUR
  #include "behaviour/show.h"
#endif
//---

//---include vocal behaviors
#if VOCAL_BEHAVIOUR
  #include "behaviour/vocal_stream.h"
#endif
//---


//---include GUI behavior
#if GUI_BEHAVIOUR
    #include "GUI/gui.h"
#endif
//---

#if LEARN_JOY_BEHAVIOUR
    #include "learn/joyStream.h"
#endif

namespace seed{

bool wakeUp(std::string behaviour, std::string instance){
    Behaviour *obj=NULL;

    if(behaviour=="alive")
        return true;

    else if(behaviour=="forget")
        obj=new ForgetBehaviour(instance);
    else if(behaviour=="remember")
        obj=new RememberBehaviour(instance);
    else if(behaviour=="test")
        obj=new TestBehaviour(instance);
    else if(behaviour=="inputStream")
        obj=new InputStreamBehaviour(instance);
    //else if(behaviour=="requestStream")
    //    obj=new RequestStreamBehaviour(instance);
    else if(behaviour=="listing")
        obj=new ListingBehaviour(instance);
    //else if(behaviour=="fg")
    //    obj=new FgBehaviour(instance); //DEPRECATED
    //else if(behaviour=="emp")
    //    obj=new EmpBehaviour(instance);
    //else if(behaviour=="$")
    //    obj=new SequenceBehaviour(instance); //DEPRECATED

    else if(behaviour=="set")
        obj=new SetBehaviour(instance);
    else if(behaviour=="get")
        obj=new GetBehaviour(instance);
    else if(behaviour=="compete")
        obj=new CompeteBehaviour(instance);
    else if(behaviour=="solve")
        obj=new SolveBehaviour(instance);
    else if(behaviour=="ltm")
        obj=new LTMBehaviour(instance);

    else if(behaviour=="rosStream")
        obj=new RosStreamBehaviour(instance);
    else if(behaviour=="rosSolve")
        obj=new RosSolveBehaviour(instance);
    else if(behaviour=="rosState")
        obj=new RosStateBehaviour(instance);
    else if(behaviour=="rosAct")
        obj=new RosActBehaviour(instance);

#if SHOW_BEHAVIOUR
    else if(behaviour=="show")
        obj=new ShowBehaviour(instance);
#endif
    
#if VOCAL_BEHAVIOUR
    else if(behaviour=="vocalStream")
        obj=new VocalStreamBehaviour(instance);
    else if(behaviour=="say")
        obj=new SayBehaviour(instance);
#endif

#if GUI_BEHAVIOUR
    else if(behaviour=="gui")
        obj=new GuiBehaviour(instance);
#endif

//    std::cout<<"waking: "<<instance<<"...\n";

    if(obj!=NULL){
        pthread_t thread_exe;
        pthread_create(&thread_exe, NULL,execution, (void*) obj);
        obj->setTid( thread_exe );
        seed_thread_list.push_back( thread_exe );
        pthread_detach(thread_exe); //detach thread to optimize memory consumption
        return true;
    }
    return false;
}


} //seed namespace
