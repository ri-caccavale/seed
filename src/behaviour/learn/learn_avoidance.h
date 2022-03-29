/* 
 * File:   learn_avoidance.h
 * Author: hargalaten
 *
 * Created on 26 aprile 2016, 16.28
 */

#ifndef LEARN_AVOIDANCE_H
#define	LEARN_AVOIDANCE_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#include "../../seed_header.h"
    
#define SONAR_RANGE 5


class SonarStreamLearnBehaviour : public IOBehaviour{
public:
    SonarStreamLearnBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
    
        //angolazione dei sonar nel paioneer (credo da destra a sinistra)
        angle.push_back(-90);
        angle.push_back(-50);
        angle.push_back(-30);
        angle.push_back(-10);
        angle.push_back(10);
        angle.push_back(30);
        angle.push_back(50);
        angle.push_back(90);
        
        contList.push_back("goRun");
        contList.push_back("goFast");
        contList.push_back("goSlow");
        contList.push_back("goNot");
        contList.push_back("goBack");
        
        contList.push_back("turnLeftAll");
        contList.push_back("turnLeft");
        contList.push_back("turnLeftFore");
        contList.push_back("turnNot");
        contList.push_back("turnRightAll");
        contList.push_back("turnRight");
        contList.push_back("turnRightFore");

        sb=nh.subscribe("/vrep/omnirob/proximity", 0, vrep_sonar_callback);

        sonar.push_back( new Ranger_device(-90,0,-0.25,"L4") );
        sonar.push_back( new Ranger_device(-75,0.55,-0.15,"L3") );
        sonar.push_back( new Ranger_device(-45,0.55,-0.1,"L2") );
        sonar.push_back( new Ranger_device(-15,0.55,-0.05,"L1") );
        sonar.push_back( new Ranger_device(15,0.55,0.05,"R1") );
        sonar.push_back( new Ranger_device(45,0.55,0.1,"R2") );
        sonar.push_back( new Ranger_device(75,0.55,0.15,"R3") );
        sonar.push_back( new Ranger_device(90,0,0.25,"R4") );
    }

    bool perceptualSchema(){
        
        std::stringstream ss;
        minSonar=SONAR_RANGE+1;
        //robot.Read();
        //robotWorld.Read();

        ros::spinOnce();
        
        pthread_mutex_lock(&memMutex);
        
        //std::vector< WM_node * > contenders = WM->getNodesByName("send");
        
        int count;
        count = wmv_get<double>("sonar.count");
        
        for(int i=0;i<count;i++){
            ss<<"sonar"<<i;
            wmv_set<double>(ss.str(),vrep_sonar[i]);

            wmv_set<double>(ss.str() + ".a",vrep_sonar_angles[i]);
            //wmv_set<double>(ss.str() + ".a",angle[i]);

            //occhio che il sonar può uscire negativo -.-"
            if(vrep_sonar[i]<minSonar && vrep_sonar[i]>=0) minSonar=vrep_sonar[i];
            ss.str("");
            
            ss<<"sonar"<<angle[i]<<"";
            
            for(int j=0; j<contList.size(); j++){
                this->setContribution(ss.str(),contList[j],(SONAR_RANGE-vrep_sonar[i])/SONAR_RANGE );
            }
            ss.str("");
            
            //std::cout<<ss.str()<<": "<<sonar[i]<<"\n";
        }
        //std::cout<<"---\n";
        
        for(int j=0; j<contList.size(); j++){
            this->setContribution("sonarMin",contList[j],(SONAR_RANGE-minSonar)/SONAR_RANGE );
        }
        
        if(minSonar<=1)
            wmv_set<double>("sonar.obstacle",1);
        else
            wmv_set<double>("sonar.obstacle",0);
        
        wmv_set<double>("sonar.globalMin",minSonar);
        
        pthread_mutex_unlock(&memMutex);
        
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //aggiorno il ritmo in base al sonar più basso
        //updateRtm(minSonar,SONAR_RANGE,0);
        //setBehaviourRtm(0.1);
        setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    
    }
    void start(){
        int count;
        std::stringstream ss;
        pthread_mutex_lock(&memMutex);   
        count=angle.size();
        wmv_set<double>("sonar.count",count);
        for(int i=0;i<count;i++){
            ss<<"sonar"<<i<<".sin";
            wmv_set<double>(ss.str(),sin(dtor(sonar[i]->angle)) );
            ss.str("");
            ss<<"sonar"<<i<<".cos";
            wmv_set<double>(ss.str(),cos(dtor(sonar[i]->angle)) );
            ss.str("");

            ss<<"sonar"<<i<<".tx";
            wmv_set<double>(ss.str(),sonar[i]->tx);
            ss.str("");
            ss<<"sonar"<<i<<".ty";
            wmv_set<double>(ss.str(),sonar[i]->ty);
            ss.str("");

            ss<<"sonar"<<i<<".name";
            wmv_set<std::string>(ss.str(),sonar[i]->id);
            ss.str("");
        }
        pthread_mutex_unlock(&memMutex);
    };
private:
    std::vector<double> angle;
    std::vector<std::string> contList;
    double minSonar;
    std::vector<Ranger_device *> sonar;
    ros::NodeHandle nh;
    ros::Subscriber sb;
};


//class SendBehaviour : public Behaviour{
//public:
//    SendBehaviour(std::string instance){
//        setName(instance2vector(instance)[0]);
//        setInstance(instance);
//        setRtm(QUIESCENCE);
//        
//        variable = instance2vector(instance)[1];
//        value = atof(instance2vector(instance)[2].c_str());
//    }
//    bool perceptualSchema(){
//        
//        return true;
//    }
//    void motorSchema(){
//        
//        pthread_mutex_lock(&memMutex);
//        
//        wmv_compete(this->getInstance(),variable,value);
//        
//        this->setBehaviourRtm(0.1);
//        
//        pthread_mutex_unlock(&memMutex);
//    }
//    void start(){}
//    void exit(){
//        pthread_mutex_lock(&memMutex);
//        
//        pthread_mutex_unlock(&memMutex);
//    }
//protected:
//    std::string variable;
//    double value;
//}; 

class GoRunBehaviour : public Behaviour{
public:
    GoRunBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.fs";
        value = 0.4;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class GoFastBehaviour : public Behaviour{
public:
    GoFastBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.fs";
        value = 0.4;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class GoSlowBehaviour : public Behaviour{
public:
    GoSlowBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.fs";
        value = 0.1;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class GoNotBehaviour : public Behaviour{
public:
    GoNotBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.fs";
        value = 0.0;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class GoBackBehaviour : public Behaviour{
public:
    GoBackBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.fs";
        value = -0.2;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

// ++++++++++++++++++++++++++++++TURN+++++++++++++++++++++++++++++++++++++++

class TurnLeftAllBehaviour : public Behaviour{
public:
    TurnLeftAllBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = -30;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnLeftBehaviour : public Behaviour{
public:
    TurnLeftBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = -15;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnLeftForeBehaviour : public Behaviour{
public:
    TurnLeftForeBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = -5;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnNotBehaviour : public Behaviour{
public:
    TurnNotBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = 0;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnRightForeBehaviour : public Behaviour{
public:
    TurnRightForeBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = 5;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnRightBehaviour : public Behaviour{
public:
    TurnRightBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = 15;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

class TurnRightAllBehaviour : public Behaviour{
public:
    TurnRightAllBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        variable = "engine.ts";
        value = 30;
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        wmv_compete(this->getInstance(),variable,value);
        //this->setBehaviourRtm(0.1);
        this->setRtm(0.1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
protected:
    std::string variable;
    double value;
};

#ifdef	__cplusplus
}
#endif

#endif	/* LEARN_AVOIDANCE_H */

