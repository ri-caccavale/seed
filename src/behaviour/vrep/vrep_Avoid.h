/* 
 * File:   vrep_avoid.h
 * Author: hargalaten
 *
 * Created on 18 dicembre 2015, 12.15
 */

#ifndef VREP_AVOID_H
#define	VREP_AVOID_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "seed_header.h"

//proximity prima di weber
//#define PROXIMITY 1

//////player/stage
#define PROXIMITY 1.8
#define WARNING 0.5

//vrep
//#define PROXIMITY 1.8
//#define WARNING 0.7


class AvoidBehaviour : public Behaviour{
public:
    AvoidBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        //Create a window
        cv::namedWindow("escape ts", 1);
    }
    bool perceptualSchema(){
        
        double* s=new double[8];
        double appSin,appCos,escapeFactor;
        int disabled;
        std::stringstream sl,sr;
        totalMin=9999,frontalMin=9999;
        escapeSin=0,escapeCos=0;
        bool rel=false, close=false;
        //indici dei sonar
        int l,r;
        //numero dei sonar considerati nell'avoidance (quelli posteriori sono ignorati)
        int involvedSonar=8;
        double th=PROXIMITY,scaling=involvedSonar/2;
        
        pthread_mutex_lock(&memMutex);
        
        //in questo ciclo vengono controllate le coppie di sonar speculari
        //      l -> left, r -> right
	for(l=0;l<involvedSonar/2;l++){
            //calcola lo speculare
            r=involvedSonar-l-1;
            
            sl<<"sonar"<<l;
            s[l]=wmv_get<double>(sl.str());
            sr<<"sonar"<<r;
            s[r]=wmv_get<double>(sr.str());
            
            if(s[l] < totalMin)
                totalMin=s[l];
            
            if(s[r] < totalMin)
                totalMin=s[r];
            
            if(s[l] < th/(scaling-l) || s[r] < th/(scaling-l)){
                //std::cout<<"sonar-"<<r<<" close: "<<s[l]<<" "<<s[r]<<" "<<th/scaling<<"\n";
                close=true;
            }
            
            //per player/stage l>=2
            if(l>=2 && s[l]<frontalMin)
                frontalMin=s[l];
            
            if(l>=2 && s[r]<frontalMin)
                frontalMin=s[r];
            
            
            appSin=wmv_get<double>(sl.str()+".sin");
            appCos=wmv_get<double>(sl.str()+".cos");
            
            if(s[l] > 5/(scaling-l) )
                escapeFactor=5/(scaling-l);
            else
                escapeFactor=s[l];
            
            escapeSin+=appSin*escapeFactor;
            escapeCos+=appCos*escapeFactor;
            
            appSin=wmv_get<double>(sr.str()+".sin");
            appCos=wmv_get<double>(sr.str()+".cos");
            
            if(s[r] > 5/(scaling-l) )
                escapeFactor=5/(scaling-l);
            else
                escapeFactor=s[r];
            
            escapeSin+=appSin*escapeFactor;
            escapeCos+=appCos*escapeFactor;
            
            sl.str("");
            sr.str("");
        }
        
        //releaser interno
        disabled=wmv_get<double>("avoid.disabled");
        
        if ( disabled==0 && close )
            rel=true;
        
        pthread_mutex_unlock(&memMutex);
        
        //stampa l'immagine del cerchio
        circleImg=cv::Mat( 500, 500, CV_8UC3, cv::Scalar(255, 255, 255));
        cv::circle(circleImg, cv::Point(250,250), 150 , cv::Scalar(255, 0, 0) , 2, 8, 0);
        if(!rel){
            cv::imshow("escape ts",circleImg);
            cv::waitKey(3);
        }
        
        return rel;
        
    }
    void motorSchema(){
        
        double escapeTs=0,escapeFs=0;
        
        escapeTs=rtod(atan2(-escapeSin,escapeCos));
        double pureTs=escapeTs;
        
        //std::cout<<"ts: "<<escapeTs<<"\n";
        escapeFs=frontalMin-WARNING;
//        escapeFs=totalMin-WARNING;
        
        if(escapeTs<-20) escapeTs=-20;
        else if(escapeTs>20) escapeTs=20;
        //else if(escapeTs>0 && escapeTs<5) escapeTs=5;
        //else if(escapeTs<0 && escapeTs>-5) escapeTs=-5;
        
        if(escapeFs>0.4) escapeFs=0.4;
        else if(escapeFs<-0.4) escapeFs=-0.4;
        
        
        
//        //controlla che non si stia bloccando
//        if(escapeFs<0.1 && escapeFs>=0 && (escapeTs<5 || escapeTs>-5 )){
//            //escapeTs= escapeTs/fabs(escapeTs) * 5;
//            std::cout<<"WARNING: avoid-stuck\n";
//            escapeFs = -0.2;
//            escapeTs = 10;
//        }
        
        //std::cout<<"fs: "<<escapeFs/2<<" ts: "<<escapeTs<<" totmin: "<<totalMin<<" frontalmin: "<<frontalMin<<"\n";
        
        pthread_mutex_lock(&memMutex);
        
        if(totalMin==frontalMin)
            updateRtm(totalMin,PROXIMITY,WARNING);
        else
            updateRtm(totalMin+0.2,PROXIMITY,WARNING);
        
        wmv_compete("engineStream","engine.fs",escapeFs/2);
        wmv_compete("engineStream","engine.ts",escapeTs);
        
        double egoYaw=wmv_get<double>("engine.yaw");
        double offset=90;
        double xav=250+150*sin(dtor(-pureTs-egoYaw+offset));
        double yav=250-150*cos(dtor(-pureTs-egoYaw+offset));
        double xrob=250+150*sin(dtor(-egoYaw+offset));
        double yrob=250-150*cos(dtor(-egoYaw+offset));
        pthread_mutex_unlock(&memMutex);
        
        std::stringstream ss;
        ss<<escapeFs;
        
        cv::putText(circleImg, ss.str().c_str() , cv::Point(10,30), 150, 1, cv::Scalar(0, 255, 0) , 2, 8, false );
        cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(0,255,0), 2, 8, 0);
        cv::line(circleImg, cv::Point(250,250), cv::Point(xrob,yrob), cv::Scalar(0,0,255), 2, 8, 0);
        cv::imshow("escape ts",circleImg);
        cv::waitKey(3);
        
    }
    void start(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>("avoid.disabled",0);
        pthread_mutex_unlock(&memMutex);
    }
    void exit(){}
protected:    
    double escapeSin;
    double escapeCos;
    double totalMin;
    double frontalMin;
    cv::Mat circleImg;
};



#ifdef	__cplusplus
}
#endif

#endif	/* VREP_AVOID_H */

