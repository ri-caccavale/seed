/* 
 * File:   mie_Gotoxy.h
 * Author: hargalaten
 *
 * Created on 20 dicembre 2012, 9.14
 */

#ifndef MIE_GOTOXY_H
#define	MIE_GOTOXY_H

#include "../../seed_header.h"

#define FAR 30//20//15//10
#define NEAR 2
#define CLOSE 1.6

class GotoxyBehaviour : public Behaviour{
public:
    GotoxyBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        rfTarget = "";
        have_target = false;

        std::vector<std::string> iv = instance2vector(instance);
        
        if(iv.size() == 2){
            //go to the pose of the landmark
            rfTarget = iv[1];
            std::cout<<"have landmark!"<<std::endl;
        }
        else {
            xTarget=atof(instance2vector(getInstance())[1].c_str());
            yTarget=atof(instance2vector(getInstance())[2].c_str());
            
            have_target = true;
            std::cout<<"have target!"<<std::endl;
        }
        
        ;
        
        std::string s = "planMarker";
        char *obj = new char[s.length() + 1];
        strcpy(obj, s.c_str());
        //world.SetPose2d(obj, xTarget, yTarget, dtor(90));
    }
    bool perceptualSchema(){
        
        bool rel=false;
        
        //if have a target frame
        if(rfTarget!="" && !have_target){
            //get target position
            ros::spinOnce();

            tf::StampedTransform transform;
            try{
                if( listener.waitForTransform("/map", "/" + rfTarget + "_lm", ros::Time(0), ros::Duration(0.1) ) ){
                    listener.lookupTransform("/map","/" + rfTarget + "_lm",ros::Time(0),transform);

                    x_vec.push_back( transform.getOrigin().x() );
                    y_vec.push_back( transform.getOrigin().y() );

                    if(x_vec.size() > 10){
                        x_vec.erase(x_vec.begin());
                        y_vec.erase(y_vec.begin());

                        have_target = true;
                    }
                    xTarget = median(x_vec);
                    yTarget = median(y_vec);

                }
            }
            catch(tf2::TransformException ex){
                std::cout<<this->getInstance()<<": ";
                ROS_ERROR("%s",ex.what());
            }

        }
        
        
        pthread_mutex_lock(&memMutex);
        x=wmv_get<double>("engine.x");
        y=wmv_get<double>("engine.y");
        yaw=wmv_get<double>("engine.yaw");
        wmv_set<double>(getInstance()+".arrived",0);
        wmv_set<double>(getInstance()+".near",0);
        
        if(rfTarget != "")
            wmv_set<double>(rfTarget+" is near",0);
        
        //calcolo della distanza euclidea dal punto XY
        dist=sqrt(((xTarget-x)*(xTarget-x))+((yTarget-y)*(yTarget-y)));
//        std::cout<<this->getInstance()<<".dist: "<<dist<<"\n";
        
        if(dist<=NEAR){
            wmv_set<double>(getInstance()+".near",1);
            if(rfTarget != "")
                wmv_set<double>(rfTarget+" is near",1);
        }
        
        if(dist>CLOSE){
            rel=true;
        }
        else{
            wmv_set<double>(getInstance()+".arrived",1);
            
            if(rfTarget != "")
                wmv_set<double>(rfTarget+" is close",1);
        }
        pthread_mutex_unlock(&memMutex);
        
        return rel;
    }
    void motorSchema(){
        
        double ts;
        double fs;
        double yawTarget;
        
        //se il coefficinete angolare è infinito (ie parallela asse y) gira di 90gradi
//        if (y==yTarget && xTarget>x) yawTarget=90;
//        else if (y==yTarget && xTarget<x) yawTarget=-90;
//        //questo è inutile
//        else if (y==yTarget && xTarget==x) yawTarget=0;
//        //altrimenti calcola il coefficiente angolare
//        else yawTarget=rtod(atan2((y-yTarget),(x-xTarget)));
        
        yawTarget=rtod(atan2((y-yTarget),(x-xTarget)));
        
        //se il verso è sbagliato gira di 180gradi
        if(yTarget<y && yawTarget>0)
            yawTarget-=180;
        else if(yTarget>y && yawTarget<0)
            yawTarget+=180;
        else if(yTarget=y)
            yawTarget+=1;
        
        //std::cout<<"yawtarget: "<<yawTarget<<", my: "<< yaw <<"\n";
        //il giro da compiere per allinearsi con il coefficiente angolare
        ts=(-1*yaw)+yawTarget;
        fs=0.3;
        
        //controlla se sto girando nel verso corretto
        if(ts>180) ts=-1*(360-ts);
        else if(ts<-180) ts=360+ts;
        
        //gira per un massimo di 30gradi
        if(ts>=30) ts=30;
        else if(ts<=-30) ts=-30;
        
        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<"(motor) fs "<<fs<<", ts "<<ts<<"\n";
        //std::cout<<"xy: "<<x<<" "<<y<<"\n";
        //invia le velocità ed aggiorna il ritmo
        
        //std::cout<<"gotoxy: "<< dist <<", "<< this->getStimulus() <<"\n";
        
        updateRtm(dist,FAR,CLOSE);
        
        wmv_compete("engineStream","engine.fs",fs);
        wmv_compete("engineStream","engine.ts",ts);
        
        
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".arrived",0);
        
        wmv_compete("engineStream","engine.fs",0);
        wmv_compete("engineStream","engine.ts",0);
        pthread_mutex_unlock(&memMutex);
    }
    
    double median(std::vector<double> scores)
    {
      double median;
      size_t size = scores.size();

      std::sort(scores.begin(), scores.end());

      if (size  % 2 == 0)
      {
          median = (scores[size / 2 - 1] + scores[size / 2]) / 2;
      }
      else
      {
          median = scores[size / 2];
      }

      return median;
    }
protected:
    tf::TransformListener listener;
    
    std::string rfTarget;
    bool have_target;
    
    std::vector<double> x_vec;
    std::vector<double> y_vec;
    
    double x;
    double y;
    double yaw;
    double dist;
    double xTarget;
    double yTarget;
    
    double timer;
}; 

#endif	/* MIE_GOTOXY_H */

