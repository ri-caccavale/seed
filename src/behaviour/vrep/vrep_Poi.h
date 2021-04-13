/*
 * File:   poi.h
 * Author: hargalaten
 *
 * Created on 1 aprile 2015, 9.37
 */

#include "../../seed_header.h"

#ifndef POI_H
#define	POI_H


class PoiBehaviour : public Behaviour{
public:
    PoiBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
    }
    bool perceptualSchema(){

        bool rel=false;
        bool armMoving=false;

        pthread_mutex_lock(&memMutex);
        x=wmv_get<double>("engine.x");
        y=wmv_get<double>("engine.y");
        yaw=wmv_get<double>("engine.yaw");
        wmv_set<double>(getInstance()+".arrived",0);

        xTarget=atof(instance2vector(getInstance())[1].c_str());
        yTarget=atof(instance2vector(getInstance())[2].c_str());

        //calcolo della distanza euclidea dal punto XY
        dist=sqrt(((xTarget-x)*(xTarget-x))+((yTarget-y)*(yTarget-y)));
//        std::cout<<this->getInstance()<<".dist: "<<dist<<"\n";

        //se il braccio si muove non posso mouovermi verso altri poi
        armMoving = wmv_get<double>("arm.moving");

        if(dist>3)
            rel=true;
        else
            wmv_set<double>(getInstance()+".arrived",1);

        pthread_mutex_unlock(&memMutex);

        return (rel && !armMoving);
    }
    void motorSchema(){

        double ts;
        double fs;
        double yawTarget;

        //se il coefficinete angolare è infinito (ie parallela asse y) gira di 90gradi
        if (y==yTarget && xTarget>x) yawTarget=90;
        else if (y==yTarget && xTarget<x) yawTarget=-90;
        //questo è inutile
        else if (y==yTarget && xTarget==x) yawTarget=0;
        //altrimenti calcola il coefficiente angolare
        else yawTarget=rtod(atan2((y-yTarget),(x-xTarget)));

        //se il verso è sbagliato gira di 180gradi
        if(yTarget<y && yawTarget>0)
            yawTarget-=180;
        else if(yTarget>y && yawTarget<0)
            yawTarget+=180;
        else if(yTarget=y)
            yawTarget+=1;

        //std::cout<<"yawtarget: "<<yawTarget<<"\n";
        //il giro da compiere per allinearsi con il coefficiente angolare
        ts=(-1*yaw)+yawTarget;
        fs=0.4;

        //controlla se sto girando nel verso corretto
        if(ts>180) ts=-1*(360-ts);
        else if(ts<-180) ts=360+ts;

        //gira per un massimo di 30gradi
        if(ts>=30) ts=30;
        else if(ts<=-30) ts=-30;

        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<"(motor) fs "<<fs<<", ts "<<ts<<"\n";
        //invia le velocità ed aggiorna il ritmo

        //std::cout<<"gotoxy: "<< dist <<", "<< this->getStimulus() <<"\n";

        //update al massimo ritmo
        updateRtm(1,2,1);

        wmv_compete("engineStream","engine.fs",fs);
        wmv_compete("engineStream","engine.ts",ts);


        pthread_mutex_unlock(&memMutex);
    }
    void start(){
        system("espeak -v it \"occhey\"");
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".arrived",0);

        wmv_compete("engineStream","engine.fs",0);
        wmv_compete("engineStream","engine.ts",0);
        pthread_mutex_unlock(&memMutex);
    }
protected:
    double x;
    double y;
    double yaw;
    double dist;
    double xTarget;
    double yTarget;
};

std::string poi_target = "";

void vrep_poi_callback(const std_msgs::String::ConstPtr& msg){
    poi_target = msg->data;
}

class PoiStreamBehaviour : public Behaviour{
public:
    PoiStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        sb=nh.subscribe("/vrep/pointing", 0, vrep_poi_callback);
    }
    bool perceptualSchema(){

        pthread_mutex_lock(&memMutex);

        WM_node *node = WM->getNodesByInstance(this->getInstance())[0];
        //se il figlio raggiunge il goal rimuovilo
        if(node->son.size()!=0 && node->son[0]->goalStatus()){
            std::cout<<"command DONE\n";
            remove(node->son[0]);
        }

        pthread_mutex_unlock(&memMutex);

        return (poi_target != "null" && poi_target != "");
    }
    void motorSchema(){

        pthread_mutex_lock(&memMutex);

        setRtm(0.1);

        WM_node *node = WM->getNodesByInstance(this->getInstance())[0];

        node->amplification = 0;

        //std::string relatedSon = "gotopoi(" + poi_target + ")";
        std::string relatedSon = "takeObject(" + poi_target + ")";

        if(node->son.size()==0 ){
            //alloca un nuovo figlio
            std::cout<<this->getInstance()<<": new son "<<relatedSon<<"\n";
            WM_node *newson = node->addSon(relatedSon);
            newson->amplification = 10;
        }
        else if (node->son[0]->instance != relatedSon ){
            //sostituisci il figlio
            std::cout<<this->getInstance()<<": change "<<node->son[0]->instance<<" to "<<relatedSon<<"\n";
            remove(node->son[0]);
            WM_node *newson = node->addSon(relatedSon);
            newson->amplification = 10;
        }



        pthread_mutex_unlock(&memMutex);
    }
    void start(){
    }
    void exit(){
    }
protected:
    ros::NodeHandle nh;
    ros::Subscriber sb;
};

#endif	/* POI_H */
