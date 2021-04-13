#include "../../seed.h"

#define KUKA_OJB_MAX_DISTANCE 2

/*
//NEVER USED
class RepeattaskBehaviour : public Behaviour{
    public:
    RepeattaskBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);
    }

    bool perceptualSchema(){

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        
        wmv_set<double>("water.used", 0 );
        wmv_set<double>("coffee.used", 0 );
        wmv_set<double>("spoon.used", 0 );
        wmv_set<double>("tea.used", 0 );
        

        remove(WM->getNodesByInstance(this->getInstance())[0]);
        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
};



class UserTakeBehaviour : public Behaviour{
    public:
    UserTakeBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      object = instance2vector(instance)[1];
    }

    bool perceptualSchema(){

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        
        wmv_set<double>(object + ".used", 1 );

        remove(WM->getNodesByInstance(this->getInstance())[0]);
        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
    std::string object;
};
*/


//GENERIC HIGH LEVEL ACTION REPRESENTATION
/*  subtask(action,target)
*       action: high level name of action.
*           [eg] "take" "give" "place" "pour"
*       target: object/position/etc. in the environment for the bottom-up stimulus.
*           [eg] "water" "coffee" "milk"
*/
class SubTaskBehaviour : public Behaviour{
    public:
    SubTaskBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);
      action = instance2vector(instance)[1];
      target = instance2vector(instance)[2];
    }

    bool perceptualSchema(){

        pthread_mutex_lock(&memMutex);
        fdistance = wmv_get<double>(target + ".distance");
        pthread_mutex_unlock(&memMutex);

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);

        updateRtm(fdistance,KUKA_OJB_MAX_DISTANCE,0);

        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
    std::string action;
    std::string target;
    double fdistance;
};


//KUKA GENERIC ACTION EXECUTION <under development>
/*  kuka(action,envFeature) | kt(action)
*       action: command to be send to the kt robot.
*           [list] "gripper(close)" "gripper(open)" "shutdown" "teach" "done" "stop"
*       envFeature: object or feature of the environment for the bottom-up stimulus.
*                   Could be NOT specified if for a fixed stimulus.
*           [eg] "water" "coffee" "milk"
*/
class KukaBehaviour : public Behaviour{
    public:
    KukaBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);
      action = instance2vector(instance)[1];

      if(instance2vector(instance).size()>2)
          feature = instance2vector(instance)[2];
      else
          feature = "null";
    }

    bool perceptualSchema(){

        if(feature=="null") {
            pthread_mutex_lock(&memMutex);
            fdistance = wmv_get<double>(feature + ".distance");
            pthread_mutex_unlock(&memMutex);
        }

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(feature=="null")
            updateRtm(0,KUKA_OJB_MAX_DISTANCE,0); //setRtm(0.01);
        else //if (wmv_get<double>("kt.teach")!=1 )
            updateRtm(fdistance,KUKA_OJB_MAX_DISTANCE,0);

        //if(wmv_get<double>(this->getInstance() + "known"))
        wmv_compete< std::string >("ktStream","ktStream.action",action );

        //remove(WM->getNodesByInstance(this->getInstance())[0]);
        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
    std::string action;
    std::string feature;
    double fdistance;
};

//KUKA GENERIC TRAJECTORY EXECUTION
/*  kukaExecute(trajectory_id)
*       trajectory_id: id of the trajectory for the kt robot.
*           [eg] N/A
*/
/*
class kukaExecuteBehaviour : public Behaviour{
    public:
    kukaExecuteBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);
      trajectory_id = instance2vector(instance)[1];
      feature = instance2vector(instance)[2];

    }

    bool perceptualSchema(){

        if(feature != "world") {
            pthread_mutex_lock(&memMutex);
            fdistance = wmv_get<double>(feature + ".distance");
            pthread_mutex_unlock(&memMutex);
        }

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(feature == "world")
            updateRtm(0,KUKA_OJB_MAX_DISTANCE,0);//setRtm(0.01);
        else
            updateRtm(fdistance,KUKA_OJB_MAX_DISTANCE,0);

        if( wmv_get<double>("kt.teach") != 1 )
            wmv_compete< std::string >("ktStream","ktStream.action", "execute(" + trajectory_id + "," + feature + ")" );

        //remove(WM->getNodesByInstance(this->getInstance())[0]);
        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
    std::string trajectory_id;
    std::string feature;
    double fdistance;
};
*/

//DMP GENERIC TRAJECTORY EXECUTION (new version of ktExecute)
/*  dmp(trajectory_id, feature)
*       trajectory_id: id of the trajectory for the kt robot.
*           [eg] N/A
*       envFeature: object or feature of the environment for the bottom-up stimulus.
*                   Could be "world" for a fixed stimulus.
*           [eg] "water" "coffee" "milk"
*/
class dmpBehaviour : public Behaviour{
    public:
    dmpBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);
      trajectory_id = instance2vector(instance)[1];
      feature = instance2vector(instance)[2];

    }

    bool perceptualSchema(){

        if(feature != "world") {
            pthread_mutex_lock(&memMutex);
            fdistance = wmv_get<double>(feature + ".distance");
            pthread_mutex_unlock(&memMutex);
        }

        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(feature == "world")
            updateRtm(0,KUKA_OJB_MAX_DISTANCE,0);//setRtm(0.01);
        else
            updateRtm(fdistance,KUKA_OJB_MAX_DISTANCE,0);

        if( wmv_get<double>("kt.teach") != 1 )
            wmv_compete< std::string >("ktStream","ktStream.action", "execute(" + trajectory_id + "," + feature + ")" );

        //remove(WM->getNodesByInstance(this->getInstance())[0]);
        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
protected:
    std::string trajectory_id;
    std::string feature;
    double fdistance;
};


/* **************** KT-STREAM **************** */

std::string kt_dist = "(tea,10.0,coffee,10.0,sugar,10.0,milk,10.0,cup,10.0,water,1.0)";
std::string kt_return;

void ros_kt_dist_callback(const std_msgs::String::ConstPtr& msg){
    kt_dist = msg->data;
}

void ros_kt_return_callback(const std_msgs::String::ConstPtr& msg){
    kt_return = msg->data;
}

// kt stands for kinesthetic teaching, renamed from kukaStreamBehaviour
class ktStreamBehaviour : public Behaviour{
    public:
    ktStreamBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      kt_pub = nh.advertise<std_msgs::String>("kt/action", 1000);

      kt_dist_sub=nh.subscribe("kt/object_dist", 2, ros_kt_dist_callback);
      kt_return_sub=nh.subscribe("kt/return", 2, ros_kt_return_callback);

      last_segment = "";
      last_kt_action = "";
      updating_instance = "";

      resetObjectMap();

      wmv_set<double>("hand.free",1);
      wmv_set<std::string>("hand.object", "null" );
      wmv_set<double>("kt.teach",0);
    }

    bool perceptualSchema(){

        ros::spinOnce();

        if(kt_dist == "")
            return true;

        pthread_mutex_lock(&memMutex);
        //setRtm(0.1);
        //get distances from rostopic in form: (obj1,dist1,obj2,dist2 ...)
        resetObjectMap();
        dist_vector = instance2vector(kt_dist);
        for(int i=1; i<dist_vector.size(); i=i+2){
            obj_map[dist_vector[i]] = atof(dist_vector[i+1].c_str());
          //std::cout<<"dist: "<<dist_vector[i]<< " "<<atof(dist_vector[i+1].c_str())<<"\n";
        }
        kt_dist = "";
        
//        wmv_set<double>("water.distance", obj_map["water"]);
//        wmv_set<double>("milk.distance", obj_map["milk"]);
//        wmv_set<double>("tea.distance", obj_map["tea"]);
//        wmv_set<double>("coffee.distance", obj_map["coffee"]);
//        wmv_set<double>("spoon.distance", obj_map["spoon"]);
        
        for(std::map<std::string, double>::iterator it = obj_map.begin(); it != obj_map.end(); ++it) {
            wmv_set<double>(it->first + ".distance", it->second );
        }

        pthread_mutex_unlock(&memMutex);
        return true;
}
    void motorSchema(){
        pthread_mutex_lock(&memMutex);

//        std::string ktAction = wmv_get<std::string>("ktStream.action");
//        double competitorsNumber = wmv_get<double>("ktStream.action.count");
//        
//        if (competitorsNumber == 1){
//            //send ktAction via topic
//            kt_msg.data = ktAction;
//            wmv_set<double>("ktStream.action.count",0);
//        }
//        else{
//            //send nullAction via topic
//            //std::cout<<"action: "<<ktAction<<" count: "<<competitorsNumber<<"\n";
//            kt_msg.data = "null";
//            ktAction = "null";
//            wmv_set<double>("ktStream.action.count",0);
//        }
        
        std::string ktAction = wmv_solve<std::string>("ktStream.action");

        if (ktAction != ""){
            //send ktAction via topic
            kt_msg.data = ktAction;
            wmv_set<double>("ktStream.action.count",0);
        }
        else{
            //send nullAction via topic
            //std::cout<<"action: "<<ktAction<<" count: "<<competitorsNumber<<"\n";
            kt_msg.data = "null";
            ktAction = "null";
            wmv_set<double>("ktStream.action.count",0);
        }
        

        //publish only if have a new action
        //if(ktAction != last_kt_action)
            kt_pub.publish(kt_msg);

        last_kt_action = ktAction;

        if(kt_return != ""){
            return2wmv(kt_return);
            kt_return = "";
        }

        pthread_mutex_unlock(&memMutex);
    }
    void exit() {
    }
    void start() {
    }
    void return2wmv(std::string kr){
        std::vector< std::string > res = instance2vector(kr);
        if(res[0] == "shutdown" ){
            //forget alive
            remove(WM->getNodesByInstance("alive")[0]);
        }
        else if(res[0] == "gripper" && res[1] == "open" ){

            //learn the most emphasized action if in teach-mode
            if(wmv_get<double>("kt.teach")==1)
                learnDemonstration("kt(gripper(open))");//,last_segment + ".done");
            //else
                //wmv_set< double >("human." + wmv_get<std::string>("hand.object"),1);

            wmv_set< double >(wmv_get<std::string>("hand.object") + ".used",1);

            wmv_set< double >( wmv_get<std::string>("hand.object") + ".taken", 0 );
            wmv_set< double >("hand.free",1);
            wmv_set<std::string>("hand.object", "null" );
        }
        else if(res[0] == "gripper" && res[1] == "close" ){

            //learn the most emphasized action if in teach-mode
            if(wmv_get<double>("kt.teach")==1)
                learnDemonstration("kt(gripper(close))");//,last_segment + ".done");

            wmv_set< double >(res[2] + ".taken", 1);
            wmv_set< double >("hand.free",0);
            wmv_set<std::string>("hand.object", res[2] );
            
        }
        else if(res[0] == "done" ){
            wmv_set<double>("kt.teach", 0 );

            wmv_set<double>("water.used", 0 );
            wmv_set<double>("coffee.used", 0 );
            wmv_set<double>("spoon.used", 0 );
            wmv_set<double>("tea.used", 0 );

            //reset all amplifications given by the teaching phase
            if(WM->getNodesByInstance("preparecoffee").size()>0)
                restore_amplification(WM->getNodesByInstance("preparecoffee")[0]);

            if(WM->getNodesByInstance("preparetea").size()>0)
                restore_amplification(WM->getNodesByInstance("preparetea")[0]);

            remove(WM->getNodesByInstance("kt(done)")[0]);
        }
        else if(res[0] == "teach" ){
            wmv_set<double>("kt.teach", 1 );
        }
        else if(res[0] == "segment"){

            std::string new_instance,new_goal;

            //save the segment instance with the ID and the object
            new_instance = "dmp(" + res[1] + "," + res[4] + ")";

            //check if new segment has a goal
            if(res[3] == "true")
                new_goal = new_instance + ".done";
            else
                new_goal = "null";

            learnDemonstration(new_instance,new_goal);

            last_segment = new_instance;
        }
        else if(res[0] == "execute" ){
            std::string executed = "dmp(" + res[1] + "," + res[2] + ")";
            wmv_set<double>(executed + ".done", 1 );
            std::cout<<"KUKA, DONE: " << executed << "\n";
        }
    }
    void learnDemonstration(std::string new_instance ,
                       std::string new_goal = "null" ){
        std::string new_releaser;
        std::stringstream ss;

        //sort all nodes of WM
        std::vector<WM_node *> sortedList = sortNodes(WM->tree2list());
        //for each node of the sorted list
        for(int i=0;i<sortedList.size();i++){
            if(sortedList[i]->name == "subtask") {

                //insert the releaser while updating the same instance
                if(sortedList[i]->instance == updating_instance && last_segment != "")
                    new_releaser = last_segment + ".done";
                //else a new instance is started
                else{
                    std::cout<<"KUKA: NEW ACTION STARTS/n";
                    new_releaser = "\"TRUE\"";
                    updating_instance = sortedList[i]->instance;
                }

                //build the PROLOG command
                ss << "updateSchema(" << sortedList[i]->instance << ","
                                      << new_instance << ","
                                      << new_releaser << ","
                                      << new_goal << ")";

                std::cout<<"toPROLOG: "<<ss.str() << "\n";

                //send the command to PROLOG
                LTM->query(ss.str()); //swipl

                //send the command to PROLOG
                LTM->query("saveLTM"); //swipl
                std::cout<<"LTM saved\n";

                //update the node in WM according with the new schema
//                WM_node *new_node = sortedList[i]->addSon(new_instance);
//                if(new_releaser == "\"TRUE\"")
//                    new_node->releaser.push_back("TRUE");
//                else
//                    new_node->releaser.push_back(new_releaser);

                std::vector<WM_node *> update_nodes = WM->getNodesByInstance(sortedList[i]->instance);
                for(int j=0; j<update_nodes.size(); j++){
                    WM_node *new_node = update_nodes[j]->addSon(new_instance);
                    if(new_releaser == "\"TRUE\"")
                        new_node->releaser.push_back("TRUE");
                    else
                        new_node->releaser.push_back(new_releaser);
                }
                std::cout<<"KUKA: "<< sortedList[i]->instance <<" UPDATED\n";
                return;
            }
        }
    }
    void restore_amplification(WM_node * root){
        //root->amplification = 0;
        root->contribution["teleology"] = 0;
        for(int i=0; i<root->son.size(); i++)
            restore_amplification(root->son[i]);
    }

    void resetObjectMap(){
        obj_map["water"] = 10;
        obj_map["milk"] = 10;
        obj_map["tea"] = 10;
        obj_map["coffee"] = 10;
        obj_map["spoon"] = 10;
    }

protected:
    ros::NodeHandle nh;
    ros::Publisher kt_pub;
    ros::Subscriber kt_dist_sub,kt_return_sub;
    std_msgs::String kt_msg;
    std::vector < std::string > dist_vector;
    std::string last_segment;
    std::string last_kt_action;
    std::string updating_instance;
    std::map<std::string, double> obj_map;
};
