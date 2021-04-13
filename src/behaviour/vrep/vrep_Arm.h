/*
 * File:   vrep_Place.h
 * Author: hargalaten
 *
 * Created on 16 dicembre 2015, 13.04
 */

#ifndef VREP_ARM_H
#define	VREP_ARM_H

#include "../../seed_header.h"


class ArmBehaviour : public Behaviour{
public:
    ArmBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        arm_command = instance2vector(instance)[1]; //there is only one command for now, which is "move"
        arm_target = instance2vector(instance)[2];
        arm_initial_location = instance2vector(instance)[3];
        arm_final_location = instance2vector(instance)[4];

        //avoidanceDisabled=false;

        //by default, I'm not controlling the arm
        arm_control = false;
        
    }
    bool perceptualSchema(){

        pthread_mutex_lock(&memMutex);

        arm_status = wmv_get<std::string>("arm.status");
        
        target_x = wmv_get<double>(arm_target + ".x");
        target_y = wmv_get<double>(arm_target + ".y");
        target_z = wmv_get<double>(arm_target + ".z");

        pthread_mutex_unlock(&memMutex);

        return true;
    }
    void motorSchema(){
        
        double distance = std::sqrt( std::pow(target_x,2) + std::pow(target_y,2) + std::pow(target_z,2) );

        pthread_mutex_lock(&memMutex);

        updateRtm(distance,5,1);
        
        if(arm_control == 0 && ( WMV.owner("arm.target") == this->getInstance() || !WM->isReleased(WMV.owner("arm.target")) ) ){
            std::cout<<this->getInstance()<<" arm was mine!"<<std::endl;
            arm_control = 1;
        }
        else if(arm_control) {
            wmv_compete<double>("", "engine.fs", 0.0);
            wmv_compete<double>("", "engine.ls", 0.0);
            wmv_compete<double>("", "engine.ts", 0.0);
        }
        else
            std::cout<<"    arm controlled by: "<<WMV.owner("arm.target")<<std::endl;
        
        std::cout<<this->getInstance()<<" arm status: "<<arm_status<<", arm control: "<<arm_control<<std::endl;
        
        if( arm_control && arm_status == "done" ){
            //movement accomplished
            
            arm_control = wmv_compete<std::string>("", "arm.target", "idle");
            
            wmv_wait<std::string>("arm.status", "idle");
            
            std::cout<<this->getInstance()<<" accomplished!"<<std::endl;
            
            if(arm_command == "move"){
                wmv_set<double>(arm_target + " is placed on " + arm_final_location, 1);
                wmv_set<double>(arm_target + " is placed on " + arm_initial_location, 0);
            }
            //else if(arm_command == "place")
                
            
            arm_control = false;
        }
        else if( arm_control && arm_status == "fail" ){
            
            arm_control = wmv_compete<std::string>("", "arm.target", "idle");
            
            wmv_wait<std::string>("arm.status", "idle");
            
            //try again!
            std::cout<<this->getInstance()<<" command FAILED, try AGAIN to acquire the ARM!"<<std::endl;
            arm_control = wmv_compete<std::string>("", "arm.target", arm_command + " " + arm_target + " " + arm_final_location);
        }
        else if( arm_status == "idle" ){
            //try to get control of the arm
            std::cout<<this->getInstance()<<" try to acquire the ARM!"<<std::endl;
            arm_control = wmv_compete<std::string>("", "arm.target", arm_command + " " + arm_target + " " + arm_final_location);

            wmv_compete<double>("", "engine.fs", 0.0);
            wmv_compete<double>("", "engine.ls", 0.0);
            wmv_compete<double>("", "engine.ts", 0.0);
        }

        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){
        pthread_mutex_lock(&memMutex);
//        wmv_set<double>(getInstance()+".done",0);
//
//        if(avoidanceDisabled){
//            //attacca l'avoidance
//            wmv_set<double>("avoid.disabled", 0);
//            avoidanceDisabled=false;
//        }

        pthread_mutex_unlock(&memMutex);
    }
private:
    std::string arm_command;
    std::string arm_target;
    std::string arm_initial_location;
    std::string arm_final_location;
    
    std::string arm_status;
    
    double target_x, target_y, target_z;
    
    bool armMoving;
    bool arm_control;
};

#endif	/* VREP_ARM_H */

