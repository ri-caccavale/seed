/* 
 * File:   vrepExec.h
 * Author: hargalaten
 *
 * Created on 22 ottobre 2014, 11.23
 */

#ifndef VREPEXEC_H
#define	VREPEXEC_H

#include "../../seed_header.h"


class vrepExecBehaviour : public Behaviour{
public:   
    vrepExecBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        sender_obj = nh.advertise<std_msgs::String>("vrep_object", 0);
        sender_comm = nh.advertise<std_msgs::String>("vrep_command", 0);
    }
    bool perceptualSchema(){
        
        return true;
    }
    void motorSchema(){
        obj.data = instance2vector(this->getInstance())[1];
        comm.data = instance2vector(this->getInstance())[2];
        sender_obj.publish(obj);
        sender_comm.publish(comm);
        
        
        pthread_mutex_lock(&memMutex);
        if(dead()) return;
        remove((WM->getNodesByInstance(this->getInstance()))[0]);
        pthread_mutex_unlock(&memMutex);
        
    }
    void start(){
	std::cout<<"vrepExec-"<<instance2vector(this->getInstance())[1]
                <<"("<<instance2vector(this->getInstance())[2]<<")\n";
    }
    void exit(){}
protected:
    ros::NodeHandle nh;
    ros::Publisher sender_obj, sender_comm;
    std_msgs::String obj,comm;
};

#endif	/* VREPEXEC_H */

