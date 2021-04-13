/* 
 * File:   mie_Gotoxy.h
 * Author: hargalaten
 *
 * Created on 20 dicembre 2012, 9.14
 */

#ifndef MIE_GOINPOS_H
#define	MIE_GOINPOS_H

#include "../../../seed_header.h"
#include <tf/transform_listener.h>

#define LINEAR_TOLLERANCE 0.02 //metri
#define ANGULAR_TOLLERANCE 0.4 //1 //deg

class GoinposBehaviour : public Behaviour{
public:
    GoinposBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        std::vector<std::string> iv = instance2vector(instance);

        rfTarget = "";
        have_target = false;

        if(iv.size() == 2){
            //go to the pose of the landmark
            rfTarget = iv[1];
            std::cout<<"have landmark!"<<std::endl;
        }
        else {
            xTarget=atof(iv[1].c_str());
            yTarget=atof(iv[2].c_str());
            yawTarget=atof(iv[3].c_str());
            have_target = true;
            std::cout<<"have target!"<<std::endl;
        }

        wmv_set<double>(getInstance()+".done",0);
    }
    bool perceptualSchema(){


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
                    yaw_vec.push_back( rtod(tf::getYaw(transform.getRotation())) );

                    if(x_vec.size() > 10){
                        x_vec.erase(x_vec.begin());
                        y_vec.erase(y_vec.begin());
                        yaw_vec.erase(yaw_vec.begin());

                        have_target = true;
                    }
//                    xTarget=transform.getOrigin().x();
//                    yTarget=transform.getOrigin().y();
//                    yawTarget=rtod(tf::getYaw(transform.getRotation()));
                    xTarget = median(x_vec);
                    yTarget = median(y_vec);
                    yawTarget = median(yaw_vec);

                }
                //have_target = true;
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
        //wmv_set<double>(getInstance()+".done",0);

//        if(rfTarget!="" && have_target)
//            wmv_set<double>("avoid.disabled",1);
//        else
//            wmv_set<double>("avoid.disabled",0);
        
        //calcolo della distanza euclidea dal punto XY
        dist_lin=sqrt(((xTarget-x)*(xTarget-x))+((yTarget-y)*(yTarget-y)));
        dist_ang=std::abs(yawTarget-yaw);

        if(dist_ang>180)
            dist_ang = std::abs(dist_ang - 360); //it is still a distance!
//        else if(dist_ang<-180)
//            dist_ang = dist_ang + 360;

//        std::cout<<"ROBOT  x: "<<x<<", y: "<<y<<", yaw: "<<yaw<<"\n";
//        std::cout<<"TARGET x: "<<xTarget<<", y: "<<yTarget<<", yaw: "<<yawTarget<<"\n\n";
//        std::cout<<this->getInstance()<<" linear: "<<dist_lin<<", angular: "<<dist_ang<<"\n";
        
        if(rfTarget != "")
            wmv_set<double>(rfTarget+" is reached",0);
        
        if(have_target && dist_lin<=LINEAR_TOLLERANCE && dist_ang<=ANGULAR_TOLLERANCE){
            wmv_set<double>(getInstance()+".done",1);
            //remove(WM->getNodesByInstance(getInstance())[0]);
            
            if(rfTarget != "")
                wmv_set<double>(rfTarget+" is reached",1);

            std::cout<<this->getInstance()<<": DONE!!!\n";

            wmv_set<double>("avoid.disabled",0);
        }

        pthread_mutex_unlock(&memMutex);
        
        return have_target;
    }
    void motorSchema(){
        
        double ts=0;
        double fs=0;
        double ls=0;
        double delta_yaw = 0;

        //se non ho raggiunto la posizione desiderata
        if(dist_lin>LINEAR_TOLLERANCE/2){

            //calcolo la direzione della posizione desiderata
            delta_yaw=rtod(atan2((yTarget-y),(xTarget-x)));
            //std::cout<<"delta_yaw: "<<delta_yaw<<"\n";

            deg180 delta_yaw_rob = delta_yaw - yaw;

            //std::cout<<"yaw: "<<yaw<<", delta_yaw: "<<delta_yaw<<" ("<<rtod(atan2((yTarget-y),(xTarget-x)))<<"), delta_yaw_rob: "<<delta_yaw_rob<<std::endl;
            //WARNING: can be singular when point is reached... in theory goal-reaching avoid this
            if(dist_lin>0.2){
                //this limitate velocities to 0.2
                ls = 0.2 * std::sin(dtor(delta_yaw_rob));
                fs = 0.2 * std::cos(dtor(delta_yaw_rob));
            }
            else {
                ls = dist_lin * std::sin(dtor(delta_yaw_rob));
                fs = dist_lin * std::cos(dtor(delta_yaw_rob));
            }

            //std::cout<<this->getInstance()<<": fs "<<fs<<", ls "<<ls<<"\n";
        }

        //se non ho raggiunto l'angolo desiderato
        if(dist_ang>ANGULAR_TOLLERANCE/2)
            //gira verso l'angolo desiderato
            ts=(-1*yaw)+yawTarget;
        
        //controlla se sto girando nel verso corretto
        if(ts>180) ts=-1*(360-ts);
        else if(ts<-180) ts=360+ts;

        //scala la velocità per non andare troppo veloce
        if(ts>90) ts=30;
        else if(ts<-90) ts=-30;
        else if(ts>45) ts=15;
        else if(ts<-45) ts=-15;
        else if(ts>10) ts=10;
        else if(ts<-10) ts=-10;


        pthread_mutex_lock(&memMutex);
        
//        std::cout<<this->getInstance()<<", cur: x "<<x<<", y "<<y<<", w "<<yaw<<"\n";
//        std::cout<<this->getInstance()<<", tar: x "<<xTarget<<", y "<<yTarget<<", w "<<yawTarget<<"\n";
//        std::cout<<this->getInstance()<<", vel: fs "<<fs<<", ls "<<ls<<", ts "<<ts<<"\n\n";

        //invia le velocità ed aggiorna il ritmo
        
        //std::cout<<"gotoxy: "<< dist <<", "<< this->getStimulus() <<"\n";
        
        updateRtm(dist_lin,10,0.3);
        
        bool result = wmv_compete<double>("","engine.fs",fs);
        wmv_compete<double>("","engine.ls",ls);
        wmv_compete<double>("","engine.ts",ts);


        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".done",0);
        
        wmv_compete<double>("","engine.fs",0);
        wmv_compete<double>("","engine.ls",0);
        wmv_compete<double>("","engine.ts",0);

        wmv_set<double>("avoid.disabled",0);
        pthread_mutex_unlock(&memMutex);
    }

    double median(std::vector<double> scores)
    {
      double median;
      size_t size = scores.size();

      std::sort(scores.begin(), scores.end());

      if (size  % 2 == 0)
          median = (scores[size / 2 - 1] + scores[size / 2]) / 2;
      else
          median = scores[size / 2];

      return median;
    }

protected:
    double x;
    double y;
    deg180 yaw;
    double dist_lin;
    double dist_ang;

    double xTarget;
    double yTarget;
    deg180 yawTarget;

    std::vector<double> x_vec;
    std::vector<double> y_vec;
    std::vector<double> yaw_vec;

    bool have_target;

    std::string rfTarget;

    ros::NodeHandle nh;
    tf::TransformListener listener;
    
    double timer;
}; 

#endif	/* MIE_GOINPOS_H */

