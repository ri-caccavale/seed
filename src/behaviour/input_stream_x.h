#include "../seed_header.h"

#include "seed/set_wmv.h"


#ifndef INPUT_STREAM_X_H
#define INPUT_STERAM_X_H

class IOBehaviour : public Behaviour{
public:
    void exit(){
        //std::cout<<getName()<<" EXITED\n";
    }
    void start(){
        std::cout<<"SYSTEM: "<<getName()<<" on!\n";
    };
};

class InputStreamBehaviour : public IOBehaviour {
public:   
    InputStreamBehaviour(std::string instance){

        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        reqStream="requestStream";

    }
    bool perceptualSchema(){
        //std::cin>>input;
        
        bool new_input = false;

        std::getline(std::cin,input);
        importance=0;
        while(input[input.size()-1]=='+'){
            input.erase(input.size()-1);
            importance++;
            
        }

        return true;
    }
    void motorSchema(){
        WM_node *son;
        WM_node *req;

        pthread_mutex_lock(&memMutex);
        if(WM!=NULL)
            if((req=WM->getNodesByInstance(reqStream)[0]) != NULL){
                son=req->addSon(input);
                //son->ltMagnitude+=importance;
            }
            else
                std::cout<<"SYSTEM: no requestStream!\n";
        pthread_mutex_unlock(&memMutex);
        
    }

    void replaceAll(std::string& str, const std::string& from, const std::string& to) {
        if(from.empty())
            return;
        size_t start_pos = 0;
        while((start_pos = str.find(from, start_pos)) != std::string::npos) {
            str.replace(start_pos, from.length(), to);
            start_pos += to.length(); // In case 'to' contains 'from', like replacing 'x' with 'yx'
        }
    }
protected:
    std::string input;
    int importance;
    std::string reqStream;

    ros::NodeHandle nh;
    ros::Subscriber goal_sub;
    std::string goal;
    bool new_goal;
};

std::string ros_input;

void ros_input_callback(const std_msgs::String::ConstPtr& msg){
    ros_input = msg->data;
}




class RosStreamBehaviour : public IOBehaviour{
public:   
    RosStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        sb=nh.subscribe(SEED_NAME + "/stream", 0, ros_input_callback);

        sr=nh.advertiseService(SEED_NAME + "/set_wmv", &RosStreamBehaviour::service_set_variable, this);
    }
    bool perceptualSchema(){
        //std::cin>>input;
        pthread_mutex_lock(&memMutex);
        ros::spinOnce();
        pthread_mutex_unlock(&memMutex);
        
        if(ros_input == "")
            return false;
        
        importance=0;
        while(ros_input[ros_input.size()-1]=='!'){
            ros_input.erase(ros_input.size()-1);
            importance++;
        }
        return true;
    }
    void motorSchema(){
        WM_node *son;
        WM_node *req;
        
        //std::cout<< "SYSTEM: " << input << "\n";
        
        pthread_mutex_lock(&memMutex);
        if(WM!=NULL){
            if((req=WM->getNodesByInstance( this->getInstance() )[0]) != NULL){
                
                if(req->son.size()!=0)
                    remove(req->son[0]);
                
                son=req->addSon(ros_input);
                //son->ltMagnitude+=importance;
            }
            else
                std::cout<<"SYSTEM: no requestStream!\n";
        }
        pthread_mutex_unlock(&memMutex);
        ros_input="";
        
    }

//service:

    bool service_set_variable(seed::set_wmv::Request  &req, seed::set_wmv::Response &res){
        wmv_set<double>(req.var,req.val);
        res.result = true;
        return true;
    }

protected:
    int importance;
    ros::NodeHandle nh;
    ros::Subscriber sb;

    ros::ServiceServer sr;
};


#endif
