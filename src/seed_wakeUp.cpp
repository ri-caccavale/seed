#define GUI_BEHAVIOUR                 1       //include behaviour for GUI visualization (needs gtk)
#define SHOW_BEHAVIOUR                1       //include show behaviour (needs GRAPHVIZ)
#define VOCAL_BEHAVIOUR               1       //include vocal_stream behaviours (needs ESPEAK)
#define NAVIGATION_BEHAVIOUR          1       //include behaviour for robot naigation trough foreward/turn speeds
#define NAVIGATION_OMNIDIRECTIONAL    1       //select omnidirectional navigation behaviors or standard ones (when false)
#define VREP_BEHAVIOUR                1       //include v-rep behaviour for i/o
#define BLOCKWORLD_BEHAVIOUR          0       //include blockworld behaviour (including exePlan)
#define LEARN_BEHAVIOUR               1       //include learning behaviour
#define EXPLAIN_BEHAVIOUR             1       //include explaining behaviour (added 01/12/2020 in SEED 4.0)
#define KINESTHETIC_BEHAVIOUR         1       //include kinesthetic teaching behaviour (added 18/02/2021 in SEED 4.0)


//seed_header provide compilation flags too
#include "seed.h"

//---include single behaviour
#include "behaviour/Forget.h"
#include "behaviour/Remember.h"
#include "behaviour/Listing.h"
#include "behaviour/Fg.h"
#include "behaviour/sequence.h"
#include "behaviour/decide.h"
#include "behaviour/test.h"
#include "behaviour/wmv_stream.h"
#include "behaviour/ltm_stream.h"
//---

//---include show behavior (added 01/12/2020 in SEED 4.0)
#if EXPLAIN_BEHAVIOUR
  #include "behaviour/input_stream_x.h"
#else
  #include "behaviour/input_stream.h"
#endif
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

//---include navigation behavior
#if NAVIGATION_BEHAVIOUR

//---include navigation behaviors depending on kinematics 
#if NAVIGATION_OMNIDIRECTIONAL
    //#include "behaviour/navigation/omnidirectional/omni_Avoid.h"
    #include "behaviour/navigation/omnidirectional/omni_Goinpos.h"
#else
    #include "behaviour/navigation/Avoid.h"
    #include "behaviour/navigation/Goinpos.h"
#endif
//---

    #include "behaviour/navigation/Wander.h"
    #include "behaviour/navigation/Gotoxy.h"
    #include "behaviour/navigation/ReachColor.h"
    #include "behaviour/navigation/mapping.h"
    //#include "behaviour/navigation/Routeto.h"
    #include "behaviour/navigation/Go.h"
    #include "behaviour/navigation/romolo_Avoid.h"
#endif

//---include vrep behavior
#if VREP_BEHAVIOUR
    #include "behaviour/vrep/vrep_IOBehaviour.h"
    //#include "behaviour/vrep/vrep_Place.h"
    #include "behaviour/vrep/vrep_Arm.h"
    #include "behaviour/vrep/vrepExec.h"
    //#include "vrep_Avoid.h"
#endif

//---include show behavior
#if BLOCKWORLD_BEHAVIOUR
  #include "behaviour/blockworld/blockWorld.h"
  #include "behaviour/blockworld/exePlan.h"
#endif
//---

//---include show behavior
#if GUI_BEHAVIOUR
  //#include "behaviour/GUI/seedGUI.h"
    #include "behaviour/GUI/gui.h"
#endif
//---

#if LEARN_BEHAVIOUR
    #include "behaviour/learn/learn_avoidance.h"
    #include "behaviour/learn/joyStream.h"
    //#include "learn_semaphore.h"
#endif

#if KINESTHETIC_BEHAVIOUR
    #include "behaviour/kinesthetic_teaching/kinesthetic_teaching.h"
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
    else if(behaviour=="fg")
        obj=new FgBehaviour(instance);
    else if(behaviour=="emp")
        obj=new EmpBehaviour(instance);
    //else if(behaviour=="cpuMonitor")
    //    obj=new CpuMonitorBehaviour(instance);
    else if(behaviour=="$")
        obj=new SequenceBehaviour(instance);

    else if(behaviour=="set")
        obj=new SetBehaviour(instance);
    else if(behaviour=="compete")
        obj=new CompeteBehaviour(instance);
    else if(behaviour=="solve")
        obj=new SolveBehaviour(instance);
    else if(behaviour=="state")
        obj=new StateBehaviour(instance);
    else if(behaviour=="ltm")
        obj=new LTMBehaviour(instance);

#if VREP_BEHAVIOUR
    else if(behaviour=="rosStream")
        obj=new RosStreamBehaviour(instance);
    else if(behaviour=="vrepExec")
        obj=new vrepExecBehaviour(instance);
    else if(behaviour=="engineStream")
        obj=new EngineStreamBehaviour(instance);
    else if(behaviour=="sonarStream")
        obj=new SonarStreamBehaviour(instance);
    else if(behaviour=="blobStream")
        obj=new BlobStreamBehaviour(instance);
    else if(behaviour=="laserStream")
        obj=new LaserStreamBehaviour(instance);
//    else if(behaviour=="place")
//        obj=new PlaceBehaviour(instance);
    else if(behaviour=="arm")
        obj=new ArmBehaviour(instance);
#endif


#if NAVIGATION_BEHAVIOUR
    else if(behaviour=="joyStream")
        obj=new JoyStreamBehaviour(instance);
    else if(behaviour=="wander")
        obj=new WanderBehaviour(instance);
    
    else if(behaviour=="avoid")
        obj=new AvoidBehaviour(instance);
    else if(behaviour=="goinpos")
        obj=new GoinposBehaviour(instance);
    
    else if(behaviour=="gotoxy")
        obj=new GotoxyBehaviour(instance);
    else if(behaviour=="reachColor")
        obj=new ReachColorBehaviour(instance);
    else if(behaviour=="map")
        obj=new MappingBehaviour(instance);
//    else if(behaviour=="routeto")
//        obj=new RoutetoBehaviour(instance);
    else if(behaviour=="go")
        obj=new GoBehaviour(instance);
#endif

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

#if BLOCKWORLD_BEHAVIOUR
    else if(behaviour=="bwPick")
        obj=new bwPickBehaviour(instance);
    else if(behaviour=="bwPut")
        obj=new bwPutBehaviour(instance);
    else if(behaviour=="bwArm")
        obj=new bwArmBehaviour(instance);
    else if(behaviour=="bwStream")
        obj=new bwStreamBehaviour(instance);
    else if(behaviour=="bwPlan")
        obj=new bwPlanBehaviour(instance);
    else if(behaviour=="bwFree")
        obj=new bwFreeBehaviour(instance);
    else if(behaviour=="bwLeaves")
        obj=new bwLeavesBehaviour(instance);

    else if(behaviour=="sat")
        obj=new SatBehaviour(instance);
    else if(behaviour=="exePlan")
        obj=new exePlanBehaviour(instance);
    else if(behaviour=="exeSeq")
        obj=new exeSeqBehaviour(instance);
    else if(behaviour=="decide")
        obj=new DecideBehaviour(instance);

#endif

#if LEARN_BEHAVIOUR
    else if(behaviour=="sonarStreamLearn")
        obj=new SonarStreamLearnBehaviour(instance);
//    else if(behaviour=="send")
//        obj=new SendBehaviour(instance);
    else if(behaviour=="goRun")
        obj=new GoRunBehaviour(instance);
    else if(behaviour=="goFast")
        obj=new GoFastBehaviour(instance);
    else if(behaviour=="goSlow")
        obj=new GoSlowBehaviour(instance);
    else if(behaviour=="goNot")
        obj=new GoNotBehaviour(instance);
    else if(behaviour=="goBack")
        obj=new GoBackBehaviour(instance);
    else if(behaviour=="turnLeftAll")
        obj=new TurnLeftAllBehaviour(instance);
    else if(behaviour=="turnLeft")
        obj=new TurnLeftBehaviour(instance);
    else if(behaviour=="turnLeftFore")
        obj=new TurnLeftForeBehaviour(instance);
    else if(behaviour=="turnNot")
        obj=new TurnNotBehaviour(instance);
    else if(behaviour=="turnRightAll")
        obj=new TurnRightAllBehaviour(instance);
    else if(behaviour=="turnRight")
        obj=new TurnRightBehaviour(instance);
    else if(behaviour=="turnRightFore")
        obj=new TurnRightForeBehaviour(instance);
//    else if(behaviour=="semaphore")
//        obj=new SemaphoreBehaviour(instance);
#endif
    
#if KINESTHETIC_BEHAVIOUR
    else if(behaviour=="ktStream")
        obj=new ktStreamBehaviour(instance);
    else if(behaviour=="kuka")
        obj=new KukaBehaviour(instance);
    else if(behaviour=="subtask")
        obj=new SubTaskBehaviour(instance);
    else if(behaviour=="dmp")
        obj=new dmpBehaviour(instance);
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
