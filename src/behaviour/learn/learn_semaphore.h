/* 
 * File:   learn_semaphore.h
 * Author: hargalaten
 *
 * Created on 7 giugno 2016, 9.03
 */

#ifndef LEARN_SEMAPHORE_H
#define	LEARN_SEMAPHORE_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "seed_header.h"
    
#define RED 16711680
#define GREEN 65280
#define YELLOW 16776960
    
#define SEMAPHORE_TIME 300 // 30 seconds
#define SEMAPHORE_DISTANCE 5 //metri

class SemaphoreBehaviour : public Behaviour{
public:
    SemaphoreBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        redSemaphore = true;
        world.SetPose2d("objRed",1,1,dtor(0));
        world.SetPose2d("objGreen",8,8,dtor(0));
        world.SetPose2d("objRed2",-1,-1,dtor(0));
        world.SetPose2d("objGreen2",8,8,dtor(0));
        
        timer=SEMAPHORE_TIME; //30 secondi
        
    }
    bool perceptualSchema(){
        
        std::stringstream ss;
        bool rel=false;
        double appColor,colorDistance;
        
        pthread_mutex_lock(&memMutex);
        
        setRtm(0.1);
        
        timer--;
        
        if(timer <= 0) {
            if(redSemaphore){
                redSemaphore = false;
                world.SetPose2d("objRed",8,8,dtor(0));
                world.SetPose2d("objGreen",1,1,dtor(0));
                
                world.SetPose2d("objRed2",8,8,dtor(0));
                world.SetPose2d("objGreen2",-1,-1,dtor(0));
            }
            else {
                redSemaphore = true;
                world.SetPose2d("objRed",1,1,dtor(0));
                world.SetPose2d("objGreen",8,8,dtor(0));
                
                world.SetPose2d("objRed2",-1,-1,dtor(0));
                world.SetPose2d("objGreen2",8,8,dtor(0));
            }
            timer = SEMAPHORE_TIME;
        }
        
        red_distance = SEMAPHORE_DISTANCE;
        green_distance = SEMAPHORE_DISTANCE;
        double count=wmv_get<double>("blob.count");
        for(int i=0;i<count;i++){
            ss<<"blob["<<i<<"]";
            appColor=wmv_get<double>(ss.str()+".color");
            colorDistance = wmv_get<double>(ss.str()+".range");
            if(appColor==RED && red_distance>colorDistance){
                red_distance=wmv_get<double>(ss.str()+".range");
            }
            else if(appColor==GREEN && green_distance>colorDistance){
                green_distance=wmv_get<double>(ss.str()+".range");
            } 
            ss.str("");
        }
        
        
        pthread_mutex_unlock(&memMutex);
        
        return rel;
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        
        setRtm(0.1);
        
        addContribution("redSemaphore","waitSemaphore",SEMAPHORE_DISTANCE - red_distance);
        addContribution("redSemaphore","cross",SEMAPHORE_DISTANCE - red_distance);
        
        addContribution("greenSemaphore","waitSemaphore",SEMAPHORE_DISTANCE - green_distance);
        addContribution("greenSemaphore","cross",SEMAPHORE_DISTANCE - green_distance);
        
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){
    }
private:
       double red_distance,green_distance;
       
       bool redSemaphore;
       int timer;
};


#ifdef	__cplusplus
}
#endif

#endif	/* LEARN_SEMAPHORE_H */

