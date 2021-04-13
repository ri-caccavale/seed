/* 
 * File:   mie_Wander.h
 * Author: hargalaten
 *
 * Created on 16 dicembre 2012, 12.37
 */

#ifndef MIE_WANDER_H
#define	MIE_WANDER_H

#include "../../seed_header.h"

class WanderBehaviour : public Behaviour{
public:
    WanderBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        
        //massima forward speed di 0.5 m/s
        double maxSpeed = 0.4;
        //massima turnspeed di 90°/s
        int maxTurn = 45, command;
        double fspeed, tspeed,xcomp,ycomp; 
       
        //fspeed is between 0 and 10
        fspeed = rand()%11;
    
        //(fspeed/10) is between 0 and 1
        fspeed = (maxSpeed/10)*fspeed;
    
        //velocità in radianti comprese fra minimo e massimo
        tspeed = rand()%(2*maxTurn);
        tspeed = tspeed-maxTurn;
        
        xcomp=cos(dtor(tspeed));
        ycomp=sin(dtor(tspeed));
        
        tspeed=atan2(ycomp,xcomp);
    
        pthread_mutex_lock(&memMutex);
        setRtm(1);
        //salvo i valori nella memoria di lavoro
//        std::cout<<"WANDER: ts: "<<rtod(tspeed)<<",fs: "<<0.2<<"\n";
        
        wmv_compete("engineStream","engine.fs",0.2);
        wmv_compete("engineStream","engine.ts",rtod(tspeed));
        
        pthread_mutex_unlock(&memMutex);
    }
    void exit(){
        
        pthread_mutex_lock(&memMutex);
        //salvo i valori nella memoria di lavoro
        wmv_compete("engineStream","engine.fs",0);
        wmv_compete("engineStream","engine.ts",0);
        pthread_mutex_unlock(&memMutex);
        
        std::cout<<"wander EXITED\n";
    }
    void start(){};
}; 


#endif	/* MIE_WANDER_H */

