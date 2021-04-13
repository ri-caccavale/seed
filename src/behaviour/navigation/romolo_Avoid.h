#include "../../seed_header.h"


//prismabot
//#define PROXIMITY 1
//#define WARNING 0.5 //0.5 old

#define AVOID_RAY 2.0 //1
#define SAFETY_RAY 1.0 //cicrcle countaining safety_box

#define SAFETY_BOX_H 1.8
#define SAFETY_BOX_W 1.2 //working on coppeliasim with the Omnirob
//#define SAFETY_BOX_H 1.5
//#define SAFETY_BOX_W 0.92 //working on coppeliasim with the Omnirob

//#define SAFETY_BOX_W 0.51 //0.55 // real_dimension (0.45) + 0.5cm each side (0.1)
//#define SAFETY_BOX_H 0.25 // real_dimension (0.15 from laser to robot edge) + 0.5cm each side (0.1)

//enable/disable plots and charts
#define AVOID_DEBUG_MODE 0

class AvoidBehaviour : public Behaviour{
public:
    AvoidBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        min_ang_old = 0;
        min_dist_old = 0;

        old_avoid_ls = 0;

        clear_last_command = false;
        
        goal_behavior = "";

        std::vector< std::string > instVec = instance2vector(instance);

        //is in form avoid(X,Y)
        if(instVec.size()==3){
            goal_x = atoi(instVec[1].c_str());
            goal_y = atoi(instVec[2].c_str());
        }
        //is in form avoid(Marker) where Marker is "markerN"
        else if(instVec.size()==2){
            goal_x = WMV.get<double>(instVec[1] + ".x");
            goal_y = WMV.get<double>(instVec[1] + ".y");
        }


// #if AVOID_DEBUG_MODE
//         //Create a window
//         cv::namedWindow("escape ts", 1);
// #endif
    }

    bool perceptualSchema(){

        min_obstacle=9999,frontalMin=9999;
        rel=false;

#if AVOID_DEBUG_MODE
        //stampa l'immagine bianca
        circleImg=cv::Mat( 500, 500, CV_8UC3, cv::Scalar(255, 255, 255));

        double xav,yav;
#endif

        std::vector< double > directions;
        const int free_cone = 80; //laser beams
        //robot diagonal is more or less 0.65 (REAL ROBOT)
        //const double free_dist = 0.6; //meters
        free_dist = AVOID_RAY/2; //meters //0.4 for real robot

        bool free = false;
        double free_min = 9999;
        double free_count = 0;

        positive_ls_free = false;
        negative_ls_free = false;

        pthread_mutex_lock(&memMutex);

        if(dead())
            return false;

        // std::vector<double> laser_dist = WMV.get< std::vector<double> >("laser.distances");
        // std::vector<double> laser_ang = WMV.get< std::vector<double> >("laser.angles");
        // double laser_count = WMV.get< double >("laser.count");
        avoid_ts = 0;
        avoid_ts_x = 0;
        avoid_ts_y = 0;
        int avoid_count = 0;

        std::vector<Point3d> seed_obstacles = WMV.get< std::vector<Point3d> >("laser.obstacles");

        //lasers shoudl be reduced sampled to 360
        int laser_count = 360;

        std::vector<double> laser_dist(laser_count); //output vector
        double app_dist;
        double a;
        for(auto k = 0; k<seed_obstacles.size(); k++){
            app_dist = sqrt(((seed_obstacles[k].x)*(seed_obstacles[k].x))+((seed_obstacles[k].y)*(seed_obstacles[k].y)));
            a = rtod(atan2((seed_obstacles[k].y),(seed_obstacles[k].x)));
            if(laser_dist[to360(a)] == 0 || app_dist<laser_dist[to360(a)]){
                laser_dist[to360(a)] = app_dist;
                //std::cout<<to360(a)<<" ("<< a <<") -> "<<app_dist<<std::endl;
            }
        }

        for(int j=-(free_cone/2); j<laser_count+(free_cone/2); j++){
            int i = to360(j);
            //in vrep somtimes can be 0... maybe to adjust in laserStream
            if(laser_dist[i]<AVOID_RAY && laser_dist[i]>0){
                
#if AVOID_DEBUG_MODE
                xav = 250 + 150 * cos( -dtor(i) );
                yav = 250 - 150 * sin( -dtor(i) );
                cv::line(circleImg, cv::Point(250, 250), cv::Point(xav, yav), cv::Scalar(0, 150, 150), 2, 8, 0);
#endif

                if(laser_dist[i]<min_obstacle){
                    min_obstacle_ang = i;
                    min_obstacle = laser_dist[i];
                }

                if(i<25 || i>335)
                    frontalMin = laser_dist[i]<frontalMin ? laser_dist[i] : frontalMin;

                avoid_count++;

                rel=true;
            }
            //std::cout<<"count: "<<free_count<<" th: "<<free_cone<<"\n";
            //std::cout<<"laser-"<<i<<": "<<laser_dist[i]<<" min_dist: "<<free_dist<<"\n";
            //std::cin>>c;

            if(free_count == free_cone){
                double app = i-(free_cone/2);
                //app = app<180? app : app - 360; // to [-180,180]
                app = to180(app);
                //std::cout<<"free_dir: "<<app<<"\n";
                directions.push_back(app);
                free_count--;

                if(app == 90)
                    positive_ls_free = true;
                else if(app == -90)
                    negative_ls_free = true;

#if AVOID_DEBUG_MODE
                xav=250+150*sin(-dtor(app));
                yav=250-150*cos(-dtor(app));
                cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(150,150,150), 2, 8, 0); //free directions -> GRAY
#endif
            }

            if(laser_dist[i] > free_dist || laser_dist[i] == 0 )
                free_count++;
            else
                free_count = 0;
        }

        
        std::string navigating_behavior = WMV.owner("engine.ts"); //assume that who controls the ts controls the robot motion
        
        //avoid compete to variables... if avoid is winning
        if( instance2vector(navigating_behavior)[0] != "avoid"){
            goal_behavior = navigating_behavior;
            
            goal_ts = WMV.get<double>("engine.ts");
            goal_fs = WMV.get<double>("engine.fs");
            goal_ls = WMV.get<double>("engine.ls");
            
            //std::cout<<"AVOID, new Navigating Behavior: "<<navigating_behavior<<std::endl;
        }
        else if( goal_behavior != ""){
            void *app_ts = WMV.get_candidate_value("engine.ts", goal_behavior).value;
            void *app_fs = WMV.get_candidate_value("engine.fs", goal_behavior).value;
            void *app_ls = WMV.get_candidate_value("engine.ls", goal_behavior).value;
            
            goal_ts = app_ts != NULL ? *((double *) app_ts) : goal_ts;
            goal_fs = app_fs != NULL ? *((double *) app_fs) : goal_fs;
            goal_ls = app_ls != NULL ? *((double *) app_ls) : goal_ls;
            
            //std::cout<<"    "<<goal_behavior<<", fs: "<<goal_fs<<", ls: "<<goal_ts<<", ts: "<<goal_ts<<std::endl;
        }


#if AVOID_DEBUG_MODE
        //std::cout<<"winning: "<<navigating_behavior<<", goal_ts: "<<goal_ts<<"\n";
        xav=250+150*sin(dtor(-goal_ts));
        yav=250-150*cos(dtor(-goal_ts));
        cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(150,0,0), 2, 8, 0); //target -> BLU
#endif

        //selection control
        double min_dist = 9999;
        double min_ang = -5; //default angle
        double ang_dist;
        //for each free direction
        for(int i=0;i<directions.size();i++){
            //get angular distance from goal
            //ang_dist = std::abs(goal_ts - directions[i]);
            ang_dist = std::abs( diff180(goal_ts, directions[i]) );
            //std::cout<<"dir: "<<directions[i]<<"\n";
            //if distance is minor
            if(ang_dist<min_dist){
                //select it as best direction
                min_dist = ang_dist;
                min_ang = directions[i];
            }
        }

        //send to motor the best direction
        avoid_ts = min_ang;//min_ang<180? min_ang : min_ang - 360;
        avoid_ts_x = std::cos( dtor(avoid_ts) );
        avoid_ts_y = std::sin( dtor(avoid_ts) );

        avoid_disabled = WMV.get<double>("avoid.disabled");

        pthread_mutex_unlock(&memMutex);

#if AVOID_DEBUG_MODE
        //stampa il cerchio
        cv::circle(circleImg, cv::Point(250,250), 150 , cv::Scalar(255, 0, 0) , 2, 8, 0);
        if(!rel){
            cv::imshow("escape ts",circleImg);
            cv::waitKey(3);
        }
#endif

        return (rel || clear_last_command);

    }
    void motorSchema(){

        //compute avoid_fs and avoid_ls

        double pure_avoid_ts=avoid_ts;
        clear_last_command = true;

        // if(avoid_ts<-30) avoid_ts=-30;
        // else if(avoid_ts>30) avoid_ts=30;

        //avoid_disabled = true; //TO BE REMOVED...

        if( inside_safe_box(min_obstacle,min_obstacle_ang) ) {
            //NOTE: cannot be singular becouse the angle is not given by a point-distance
            //std::cout<<"AVOID, INSIDE SAFE BOX!"<<std::endl;
            avoid_fs = -0.3 * std::cos( dtor(min_obstacle_ang) ) + 0.2;
            //avoid_fs = -0.2 * std::cos( dtor(min_obstacle_ang) );
            avoid_ls = -0.2 * std::sin( dtor(min_obstacle_ang) );

            if(avoid_disabled)
                avoid_ts = goal_ts;

        } else if( !avoid_disabled ){
            avoid_fs = 0.2;
            avoid_ls = 0;
        } else {
            avoid_ts = goal_ts;
            avoid_fs = goal_fs;
            avoid_ls = goal_ls;
        }

//        if(avoid_fs>0.2) avoid_fs=0.2;
//        //else if(avoid_fs<0) avoid_fs=0;
//        else if(avoid_fs<-0.1) avoid_fs=-0.1;

        if(avoid_ts<-15) avoid_ts=-15;
        else if(avoid_ts>15) avoid_ts=15;

        if(avoid_fs>0.1) avoid_fs=0.1;
        //else if(avoid_fs<0) avoid_fs=0;
        else if(avoid_fs<-0.1) avoid_fs=-0.1;

        if(avoid_ls>0.1) avoid_ls=0.1;
        else if(avoid_ls<-0.1) avoid_ls=-0.1;

        //leva dalla memoria l'ultimo comando dato se ho finito di fare avoidance
        if(!rel && clear_last_command){
            avoid_fs = 0; avoid_ls = 0; avoid_ts = 0;
            clear_last_command = false;
        }

        pthread_mutex_lock(&memMutex);

        updateRtm(min_obstacle,AVOID_RAY,SAFETY_RAY);

//       std::cout<<"AVOID: min_obs: "<<min_obstacle_ang<<", "<<min_obstacle<<"\n";
//       if(!avoid_disabled)
//           std::cout<<"AVOID (enabled), ts: "<<avoid_ts<<",fs: "<<avoid_fs<<",ls: "<<avoid_ls<<"\n";
//       else
//           std::cout<<"AVOID (disabled), ts: "<<avoid_ts<<",fs: "<<avoid_fs<<",ls: "<<avoid_ls<<"\n";

        //avoid compete
        wmv_compete<double>("engineStream","engine.ts", avoid_ts);
        wmv_compete<double>("engineStream","engine.fs", avoid_fs);
        wmv_compete<double>("engineStream","engine.ls", avoid_ls);

        pthread_mutex_unlock(&memMutex);


#if AVOID_DEBUG_MODE
//        if(std::abs(avoid_ts) > 180)
//            std::cout<<"AVOID-TS: \t"<<avoid_ts<<"\t\t ERROR!!!\n";
//        else
//            std::cout<<"AVOID-TS: \t"<<avoid_ts<<"\n";

        double xav=250+150*sin(-dtor(pure_avoid_ts));
        double yav=250-150*cos(-dtor(pure_avoid_ts));
        double xrob=250+150*sin(dtor(0));
        double yrob=250-150*cos(dtor(0));

        std::stringstream ss;
        ss<<avoid_fs;

        cv::putText(circleImg, ss.str().c_str() , cv::Point(10,30), 150, 1, cv::Scalar(0, 255, 0) , 2, 8, false );
        cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(0,255,0), 2, 8, 0);
        cv::line(circleImg, cv::Point(250,250), cv::Point(xrob,yrob), cv::Scalar(0,0,255), 2, 8, 0);
        cv::imshow("escape ts",circleImg);
        cv::waitKey(3);
#endif

    }
    void start(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>("avoid.disabled",0);
        pthread_mutex_unlock(&memMutex);
    }
    void exit(){}
    int to360(int n){
        int rest = n%360;
        if(rest<0) return 360+rest;
        else return rest;
    }
    double to180(int n){
        n = to360(n);
        if(n>180) return n-360;
        else if(n<=-180) return 360+n;
        else return n;
    }
    double diff180(double targetA, double sourceA){
        double a = targetA - sourceA;
        a += (a>180) ? -360 : (a<-180) ? 360 : 0;
        return a;
    }
    bool inside_safe_box(double obs_dist, double obs_ang){
        double obs_x = std::abs( obs_dist * std::cos( dtor(obs_ang) ) );
        double obs_y = std::abs( obs_dist * std::sin( dtor(obs_ang) ) );

        return ( obs_x <= SAFETY_BOX_W/2 && obs_y <= SAFETY_BOX_H/2 );
    }

protected:
#if AVOID_DEBUG_MODE
    cv::Mat circleImg;
#endif

    double free_dist;

    double min_obstacle;
    double min_obstacle_ang;

    double frontalMin;

    double goal_ts;
    double goal_fs;
    double goal_ls;

    double avoid_area;

    double goal_x, goal_y;
    
    std::string goal_behavior;

    double avoid_ts;
    double avoid_fs;
    double avoid_ls;
    double avoid_ts_x;
    double avoid_ts_y;

    double min_ang_old;
    double min_dist_old;

    double old_avoid_ls;
    double old_totalMin;

    bool clear_last_command;
    bool rel;

    bool avoid_disabled;

    bool positive_ls_free;
    bool negative_ls_free;
};
