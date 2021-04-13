/* 
 * File:   mie_Gotoxy.h
 * Author: hargalaten
 *
 * Created on 20 dicembre 2012, 9.14
 */

#ifndef MIE_GO_H
#define	MIE_GO_H

#include "../../seed_header.h"

#include <ctime>
#include <ratio>
//#include <chrono>


//go feed forward
class GoBehaviour : public Behaviour{
public:
    GoBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        std::vector<std::string> iv = instance2vector(instance);

        //m/s
        fs=atof(iv[1].c_str());
        ls=atof(iv[2].c_str());
        ts=atof(iv[3].c_str());

        //sec
        time=atof(iv[4].c_str());

        // begin_clock = clock();
        clock.tic();

        started = false;
        done = false;

        wmv_set<double>(getInstance()+".done",0);
    }
    bool perceptualSchema(){
        
        return !done;
    }
    void motorSchema(){

        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<" fs "<<fs<<", ls "<<ls<<", ts "<<ts<<"\n\n";

        //invia le velocità ed aggiorna il ritmo
        
        //std::cout<<"gotoxy: "<< dist <<", "<< this->getStimulus() <<"\n";
        
        setRtm(0.01);
        
        double elapsed = clock.toc();

        if(started && elapsed >= time){
            wmv_set<double>(getInstance()+".done",1);
            done = true;

            std::cout<<this->getInstance()<<" DONE"<<"\n\n";

            wmv_compete("engineStream","engine.fs",0);
            wmv_compete("engineStream","engine.ls",0);
            wmv_compete("engineStream","engine.ts",0);

            pthread_mutex_unlock(&memMutex);

            return;
        }
        
        bool result = wmv_compete("engineStream","engine.fs",fs);
        wmv_compete("engineStream","engine.ls",ls);
        wmv_compete("engineStream","engine.ts",ts);

        if(!started && result){
            started = true;
            //begin_clock = clock();
            clock.tic();
        } else if(started && !result){
            std::cout<<this->getInstance()<<" UNABLE TO SEND!! \n";
            //fail
        }

        std::cout<<this->getInstance()<<" res: "<<result<<" fs "<<fs<<", ls "<<ls<<", ts "<<ts<<" elapsed: "<<elapsed<<"\n\n";

        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".done",0);

        pthread_mutex_unlock(&memMutex);
    }

protected:
    double fs,ls,ts;

    double time;

    //clock_t begin_clock;
    seed::time::Clock clock;

    bool started;
    bool done;
}; 

#endif	/* MIE_GOINPOS_H */

