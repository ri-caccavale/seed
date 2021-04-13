/* 
 * File:   mie_ReachColor.h
 * Author: hargalaten
 *
 * Created on 7 gennaio 2013, 11.16
 */

#ifndef MIE_REACHCOLOR_H
#define	MIE_REACHCOLOR_H

#include "../../seed_header.h"

#define RED 16711680
#define YELLOW 16776960
#define GREEN 65280
#define BLUE 255
#define ORANGE 16753920
#define PINK 16761035
#define BROWN 10824234

#define MAXDIST 10
#define MINDIST 1

class ReachColorBehaviour : public Behaviour{
public:
    ReachColorBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        setColor(instance2vector(instance)[1]);
        //colorName = instance2vector(instance)[1];
    }
    bool perceptualSchema(){
        
        std::stringstream ss;
        blobPos=-1;
        blobDistance=100;
        int present,reached;
        //double appColor;
        std::string appColor; //vrep
        bool rel=false;
        
        pthread_mutex_lock(&memMutex);
        present=wmv_get<double>(colorName+".present");
        if(present){
            double count=wmv_get<double>("blob.count");
            for(int i=0;i<count;i++){
                ss<<"blob["<<i<<"]";
                //appColor=wmv_get<double>(ss.str()+".color");
                appColor=wmv_get<std::string>(ss.str()+".color"); //vrep
                if(appColor==colorName){ //vrep
                //if(appColor==color){
                    blobPos=wmv_get<double>(ss.str()+".x");
                    blobDistance=wmv_get<double>(ss.str()+".range");
                }
                ss.str("");
            }
            
            //calcola il centro della finestra
            center=wmv_get<double>("blob.width");
            center=center/2;

            //releaser interno
            reached=wmv_get<double>(colorName+".reached");
            if(!reached)
                rel=true;
        }
        pthread_mutex_unlock(&memMutex);
        
        return rel;
    }
    void motorSchema(){
        
        double fs=0,ts=0;
        
        //velocità default
        fs=0.4;
        //calcola il centro della sezione colorata (blob)
        //e ruota finchè non si trova al centro dell'oggetto
        if(blobPos<center-20) ts=20;
        else if(blobPos>center+20)
            ts=-20;
        else if(blobPos<center-10)
            ts=10;
        else if(blobPos>center+10)
            ts=-10;
        else
            ts=0;
        //la velocità dimezza avvicinandosi
        if(blobDistance < 3) fs=fs/2;
        else if(blobDistance < 2) fs=fs/4;
        
        pthread_mutex_lock(&memMutex);
        
        updateRtm(blobDistance,MAXDIST,MINDIST);
        
        wmv_compete("engineStream","engine.fs",fs);
        wmv_compete("engineStream","engine.ts",ts);
        
        //std::cout<<"reachColor, pos: "<<blobPos<<", cen: "<<center<<", ts: "<<ts<<std::endl;
//        std::cout<<"reachColor: "<< this->getStimulus() <<" -> "<< blobDistance <<"\n";
        
        
        pthread_mutex_unlock(&memMutex);
    }
    void setColor(std::string colorString){
        
        colorName=colorString;
        
        if(colorString=="red")
            color=RED;
        else if(colorString=="blue")
            color=BLUE;
        else if(colorString=="green")
            color=GREEN;
        else if(colorString=="yellow")
            color=YELLOW;
        else if(colorString=="orange")
            color=ORANGE;
        else if(colorString=="pink")
            color=PINK;
        else if(colorString=="brown")
            color=BROWN;
        else
            color=0;
    }
    void start(){}
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_compete("engineStream","engine.fs",0);
        wmv_compete("engineStream","engine.ts",0);
        pthread_mutex_unlock(&memMutex);
    }
protected:
    double color;
    std::string colorName;
    double center;
    double blobDistance;
    double blobPos;
};

#endif	/* MIE_REACHCOLOR_H */

