#include "../seed_header.h"

#include "seed/set_wmv.h"
#include "seed/add_node.h"
#include "seed/del_node.h"

#include "seed/set_regulation_value.h"
#include "seed/add_regulated_nodes.h"
#include "seed/del_regulated_nodes.h"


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
        std::vector<WM_node *> reqs;
        
        //std::cout<< "SYSTEM: " << input << "\n";
        
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;

        reqs=WM->getNodesByInstance( reqStream );
        if(reqs.size()>0){
            
            son=reqs[0]->addSon(input);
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




class RosStreamBehaviour : public IOBehaviour{
public:   
    RosStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        sb_local_stream=nh.subscribe(SEED_NAME + "/stream", 0, &RosStreamBehaviour::ros_input_callback, this);
        sb_local_state=nh.subscribe(SEED_NAME + "/state", 0, &RosStreamBehaviour::ros_state_callback, this);
        sb_local_reg=nh.subscribe(SEED_NAME + "/regulation", 0, &RosStreamBehaviour::ros_regulation_callback, this);

        sb_global_stream=nh.subscribe("seed/stream", 0, &RosStreamBehaviour::ros_input_callback, this);
        sb_global_state=nh.subscribe("seed/state", 0, &RosStreamBehaviour::ros_state_callback, this);

        ss_wmv=nh.advertiseService(SEED_NAME + "/set_wmv", &RosStreamBehaviour::service_set_variable, this);
        ss_add=nh.advertiseService(SEED_NAME + "/add_node", &RosStreamBehaviour::service_add_node, this);
        ss_del=nh.advertiseService(SEED_NAME + "/del_node", &RosStreamBehaviour::service_del_node, this);

        ss_set_reg=nh.advertiseService(SEED_NAME + "/set_regualtion_value", &RosStreamBehaviour::service_set_regulation_value, this);
        ss_add_reg=nh.advertiseService(SEED_NAME + "/add_regulated_nodes", &RosStreamBehaviour::service_add_regulated_nodes, this);
        ss_del_reg=nh.advertiseService(SEED_NAME + "/del_regulated_nodes", &RosStreamBehaviour::service_del_regulated_nodes, this);
    }
    bool perceptualSchema(){
        //std::cin>>input;
        pthread_mutex_lock(&memMutex);
        ros::spinOnce();

        if(!ros::ok()){
            std::cout<<"SEED (ros_stream): ROS shutdown received..."<<std::endl;
            remove(WM);
            ros_input = "";
        }

        pthread_mutex_unlock(&memMutex);
        
        if(ros_input == "")
            return true;
        
        importance=0;
        while(ros_input[ros_input.size()-1]=='!'){
            ros_input.erase(ros_input.size()-1);
            importance++;
        }
        return true;
    }
    void motorSchema(){
        WM_node *son;
        std::vector<WM_node *> reqs;

        if(ros_input == "")
            return;
        
        //std::cout<< "SYSTEM: " << input << "\n";
        
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;

        reqs=WM->getNodesByInstance( "requestStream" );
        if(reqs.size()>0){
            
            son=reqs[0]->addSon(ros_input);
            //son->ltMagnitude+=importance;
        }
        else
            std::cout<<"SYSTEM: no requestStream!\n";
        
        pthread_mutex_unlock(&memMutex);
        ros_input="";
        
    }

//callbacks:

    void ros_input_callback(const std_msgs::String::ConstPtr& msg){
        ros_input = msg->data;
    }

    void ros_state_callback(const std_msgs::String::ConstPtr& msg){
        ros_state = msg->data;
        if(ros_state == ""){
            std::cout<<ansi::cyan<<SEED_NAME<<", skipped empty msg"<<ansi::end<<std::endl;
            return; //skip empty messages
        } 
        std::cout<<ansi::cyan<<SEED_NAME<<", received: "<<ros_state<<ansi::end<<std::endl;
        if(ros_state[0] == '-'){
            char c;
            std::stringstream ss(ros_state);
            ss >> c>>ros_state;
            wmv_set<double>(ros_state,0.0);
        }
        else
            wmv_set<double>(ros_state,1.0);
    }

    void ros_regulation_callback(const std_msgs::String::ConstPtr& msg){
        std::stringstream ss(msg->data);
        std::string source;
        double value;

        while(ss>>source>>value){
            //std::cout<<"source: "<<source<<", value: "<<value<<std::endl;
            WM->updateContribution(source,value);
        }
    }

//service:

    bool service_set_variable(seed::set_wmv::Request  &req, seed::set_wmv::Response &res){
        wmv_set<double>(req.variable,req.value);
        res.result = true;
        return true;
    }

    bool service_add_node(seed::add_node::Request  &req, seed::add_node::Response &res){
        std::vector<WM_node *> reqs;

        reqs=WM->getNodesByInstance( "requestStream" );
        if(reqs.size()>0){
            reqs[0]->addSon(req.instance);
            //son->ltMagnitude+=importance;
            res.result = true;
        }
        else{
            std::cout<<"SYSTEM: no requestStream!\n";
            res.result = false;
        }

        return res.result;
    }

    bool service_del_node(seed::del_node::Request  &req, seed::del_node::Response &res){
        std::vector<WM_node *> reqs;

        reqs=WM->getNodesByInstance( req.instance );
        if(reqs.size()>0){
            remove(reqs[0]);
            res.result = true;
        }
        else{
            res.result = false;
        }

        return res.result;
    }



    bool service_set_regulation_value(seed::set_regulation_value::Request  &req, seed::set_regulation_value::Response &res){
        WM->updateContribution(req.source,req.value);
        res.result = true;
        return true;
    }

    bool service_add_regulated_nodes(seed::add_regulated_nodes::Request  &req, seed::add_regulated_nodes::Response &res){
        for(auto i=0; i<req.nodes.size(); i++)
            setContribution(req.source,req.nodes[i],req.value);
        res.result = true;
        return true;
    }

    bool service_del_regulated_nodes(seed::del_regulated_nodes::Request  &req, seed::del_regulated_nodes::Response &res){
        for(auto i=0; i<req.nodes.size(); i++)
            delContribution(req.source,req.nodes[i]);
        res.result = true;
        return true;
    }

protected:
    int importance;
    ros::NodeHandle nh;
    ros::Subscriber sb_local_stream;
    ros::Subscriber sb_local_state;
    ros::Subscriber sb_local_reg;

    ros::Subscriber sb_global_stream;
    ros::Subscriber sb_global_state;

    ros::ServiceServer ss_wmv;
    ros::ServiceServer ss_add;
    ros::ServiceServer ss_del;

    ros::ServiceServer ss_set_reg;
    ros::ServiceServer ss_add_reg;
    ros::ServiceServer ss_del_reg;

    std::string ros_input;
    std::string ros_state;
};


#endif
