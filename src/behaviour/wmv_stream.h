#include "../seed_header.h"
#include <ctype.h>

class WMVBehaviour : public Behaviour{
public:
    // void exit(){
    // }
    //void start(){
    //}
    std::string getStringType(std::string strVal)
    {
        if(isdigit(strVal[0]) && strVal.find(".") != std::string::npos){
            return "double";
        }else if(isdigit(strVal[0])){
            return "int";
        }else if(strVal=="TRUE" || strVal=="FALSE"){
            return "bool";
        }else
            return "string";
    }
    void cond_loop(){
        if(rate==0)
            //remove(WM->getNodesByInstance(this->getInstance())[0]);
            wmv_set<double>(this->getInstance() + ".done",1);
        else
            setRtm(rate);
    }

protected:
    std::string varname,varvalue,vartype;
    double rate;
};


/*
*   set a WMV to a specific value:
*       set(varName,varValue,rtm=0) 
*           varName: name of the WMV to set
*           varValue: desired value (bool string or double)
*           rtm (optional): period-rate of setting (only once if 0)
*/
class SetBehaviour : public WMVBehaviour{
    public:
    SetBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      varname = instance2vector(instance)[1];
      varvalue = instance2vector(instance)[2];

      if(instance2vector(instance).size()==4)
        rate = ston(instance2vector(instance)[3]);
      else
        rate = 0;

      //guess var type
      vartype = getStringType(varvalue);
      std::cout<<"vartype: "<<vartype<<"\n";
    }

    bool perceptualSchema(){
      return true;
      }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            wmv_set<double>(varname, ston(varvalue) );
        } else if(vartype == "int"){
            wmv_set<double>(varname, ston(varvalue) );
        } else if(vartype == "bool"){
            wmv_set<bool>(varname, varvalue=="TRUE"?true:false );
        } else {
            wmv_set<std::string>(varname, varvalue );
        }

        cond_loop();
        pthread_mutex_unlock(&memMutex);
    }
    void start(){
    }
    void exit(){
        //clean the variable
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            wmv_set<double>(varname, 0.0 );
        } else if(vartype == "int"){
            wmv_set<double>(varname, 0 );
        } else if(vartype == "bool"){
            wmv_set<bool>(varname, false );
        } else {
            wmv_set<std::string>(varname, varvalue );
        }
        wmv_set<double>(this->getInstance() + ".done",0);
        pthread_mutex_unlock(&memMutex);
    }
};


/*
*   compete to set a value for a WMV (suffer of contention):
*       set(varName,varType,varValue)
*           varName: name of the WMV to contend
*           varType: type of the WMV to contend (string, bool, int, double)
*           varValue: desired value (bool string or double)
*           period: rtm of the behavior, i.e. the rate of the competition (rate of access to the variable)
*/
class CompeteBehaviour : public WMVBehaviour{
    public:
    CompeteBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      //varowner = instance2vector(instance)[1]; //this is not used anymore from SEED 4.0
      varowner = "none";
      varname = instance2vector(instance)[1];
      vartype = instance2vector(instance)[2];
      varvalue = instance2vector(instance)[3];

      if(instance2vector(instance).size()==5)
        rate = ston(instance2vector(instance)[4]);
      else
        rate = 0;
    }

    bool perceptualSchema(){

        //NOTE: competition MUST be made in the perceptualSchema, this allows the behavior to subscribe
        //      to the shared variables even if it cannot win. When an event occurs and the behavior is
        //      released it is already subscribed to the competition, avoiding other competeing behaviors
        //      (already released but less emphasized) to "sneak in" before the subscription.

        pthread_mutex_lock(&memMutex);

        if(vartype == "double"){
            wmv_compete<double>(varowner, varname, ston(varvalue) );
        } else if(vartype == "int"){
            wmv_compete<double>(varowner, varname, ston(varvalue) );
        } else if(vartype == "bool"){
            wmv_compete<bool>(varowner, varname, varvalue=="TRUE"?true:false );
        } else {
            wmv_compete<std::string>(varowner, varname, varvalue );
        }

        //if(varname == "rover.command")
        //    std::cout<<ansi::magenta<<varvalue<<" competing: "<<seed_global_clk.toc()<<" with emph: "<<WM->getInstanceEmphasis(this->getInstance())<<ansi::end<<std::endl;

        cond_loop();
        //updateRtm(1,2,1); //fixed at maximum
        pthread_mutex_unlock(&memMutex);

        return true;
      }
    void motorSchema(){
    }
    void start(){
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(this->getInstance() + ".done",0);
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string varowner;
};



/*
*   solve the competition for a WMV (suffer of contention):
*       solve(varName,topic,period)
*           varName: name of the contended WMV 
*           varType: type of the contended WMV (string, bool, int, double)
*           topic: name of the toipic to publish with the retreived value
*           period: rtm of the behavior, i.e. duration of the competition (time to compete to that variable)
*
*       WARNING: less emphasized behaviors may "sneak in" if the behavior (which is supposed to win) subscribes
*                late to the competition (e.g, if it is just been allocated)
*
*       NOTE: since the emphasis check is made by the solving behavior, to avoid the sneaking in problem a possible 
*             solution could be for competing behaviors to subscribe themselves to the competition ON-START and to
*             unsubscribe themselves from the competition ON-EXIT. In fact, if competing behaviors are not released
*             or not sufficiently emphasized they are ignored by the solving behavior anyway.
*/
class SolveBehaviour : public WMVBehaviour{
    public:
    SolveBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      //varowner = instance2vector(instance)[1]; //this is not used anymor from SEED 4.0
      varowner = "none";
      varname = instance2vector(instance)[1];
      vartype = instance2vector(instance)[2];
      topic = instance2vector(instance)[3];

      if(instance2vector(instance).size()==5)
        rate = ston(instance2vector(instance)[4]);
      else
        rate = 0;

        if(vartype == "double"){
            pb = nh.advertise<std_msgs::Float32>(topic, 1);
        } else if(vartype == "int"){
            pb = nh.advertise<std_msgs::UInt32>(topic, 1);
        } else if(vartype == "bool"){
            pb = nh.advertise<std_msgs::Bool>(topic, 1);
        } else {
            pb = nh.advertise<std_msgs::String>(topic, 1);
        }

    }

    bool perceptualSchema(){
      return true;
      }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            std_msgs::Float32 msg;
            msg.data = wmv_solve<double>(varname);
            pb.publish(msg);
        } else if(vartype == "int"){
            std_msgs::UInt32 msg;
            msg.data = wmv_solve<double>(varname);
            pb.publish(msg);
        } else if(vartype == "bool"){
            std_msgs::Bool msg;
            msg.data = wmv_solve<bool>(varname);
            pb.publish(msg);
        } else {
            std_msgs::String msg;
            msg.data = wmv_solve<std::string>(varname);
            pb.publish(msg);

            //if(varname == "rover.command")
            //    std::cout<<ansi::magenta<<"rover.command solved at "<<seed_global_clk.toc()<<", winner is "<<msg.data<<ansi::end<<std::endl;
        }

        cond_loop();
        ros::spinOnce();
        pthread_mutex_unlock(&memMutex);
    }
    void start(){
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(this->getInstance() + ".done",0);
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string varowner;
    std::string topic;

    ros::NodeHandle nh;
    ros::Publisher pb;
};



/*
*   state a variable to be true or false and publish it on a specific topic. 
*   The topic is always of type String and the value is "varName" if this node is active 
*   (ie. released and not accomplished) and "-varName" otherwise.
*       state(varName,topic)
*           varName: the anme of the variable to be stated
*           topic: name of the toipic to publish with the retreived value
*       NOTE: The value is published only ONCE everytime the node is activated/deactivated
*/
class StateBehaviour : public WMVBehaviour{
    public:
    StateBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      varname = instance2vector(instance)[1];
      topic = instance2vector(instance)[2];
      
      pb = nh.advertise<std_msgs::String>(topic, 1, true); //this is latched!!

      releaser_status = false;
    }
    bool perceptualSchema(){
        pthread_mutex_lock(&memMutex);

        if(getReleaser() != releaser_status){
            std_msgs::String msg;

            releaser_status = getReleaser();
            
            if(releaser_status)
                msg.data = varname;
            else
                msg.data = "-" + varname;

            pb.publish(msg);
        }

        pthread_mutex_unlock(&memMutex);

        ros::spinOnce();

        return true;
      }
    void motorSchema(){
        //do nothing
    }
    void start(){
        //NOTE: this empty message is sent because the first message is somethimes skipped by ROS
        std_msgs::String msg;
        msg.data = "";
        pb.publish(msg);
        ros::spinOnce();
        usleep(100000);
    }
    void exit(){
    }
protected:
    std::string varowner;
    std::string topic;

    bool releaser_status;

    ros::NodeHandle nh;
    ros::Publisher pb;
};