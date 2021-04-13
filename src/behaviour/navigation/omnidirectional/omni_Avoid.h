#include "../../../seed_header.h"

//proximity prima di weber
//#define PROXIMITY 1

//////player/stage
//#define PROXIMITY 1.8
//#define WARNING 0.5


//prismabot
//#define PROXIMITY 1
//#define WARNING 0.5 //0.5 old

#define AVOID_RAY 1
#define SAFETY_RAY 0.7 //cicrcle countaining safety_box

#define AVOID_MAX_OBS_DIST 5 //max distance of percepted obstacles

#define SAFETY_BOX_H 0.98
#define SAFETY_BOX_W 0.65 //simulation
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
        
        goal_behavior = "";
        rel=false;
    }

    bool perceptualSchema(){

        

#if AVOID_DEBUG_MODE
        //stampa l'immagine bianca
        circleImg=cv::Mat( 500, 500, CV_8UC3, cv::Scalar(255, 255, 255));
        
        double xav,yav;
#endif


        pthread_mutex_lock(&memMutex);

        if(dead())
            return false;
        
        
        avoid_ts = 0;

        std::vector<Point3d> seed_obstacles = wmv_get< std::vector<Point3d> >("laser.obstacles");

        double current_magnitude = 0;
        double current_direction = 0;
        
        double cumulative_magnitude = 0;
        double cumulative_direction = 0;
        
        min_obstacle_dist = 100;
        
        for(auto k = 0; k<seed_obstacles.size(); k++){
            
            current_magnitude = sqrt(((seed_obstacles[k].x)*(seed_obstacles[k].x))+((seed_obstacles[k].y)*(seed_obstacles[k].y)));
            current_direction = atan2((seed_obstacles[k].y),(seed_obstacles[k].x));
            
            if(current_magnitude < min_obstacle_dist){
                min_obstacle_dist = current_magnitude;
                min_obstacle_ang = rtod( current_direction );
            }
            
            //cumulative_magnitude += std::pow(2,current_magnitude);
            //cumulative_direction += std::pow(2,current_magnitude) * current_direction;
            //cumulative_magnitude = cumulative_magnitude + ( AVOID_MAX_OBS_DIST - current_magnitude );
            //cumulative_direction = cumulative_direction + ( (AVOID_MAX_OBS_DIST - current_magnitude) * to360( rtod( current_direction ) ) ); //closer is stronger
            cumulative_magnitude = cumulative_magnitude + std::pow(4, AVOID_MAX_OBS_DIST - current_magnitude );
            cumulative_direction = cumulative_direction + ( std::pow(4, AVOID_MAX_OBS_DIST - current_magnitude ) * to360( rtod( current_direction ) ) ); //closer is stronger
            
#if AVOID_DEBUG_MODE
            xav = 250 + 150 * cos(current_direction);
            yav = 250 - 150 * sin(current_direction);
            cv::line(circleImg, cv::Point(250, 250), cv::Point(xav, yav), cv::Scalar(0, 150, 150), 2, 8, 0);
#endif
            
        }
        
//        std::cout<<"  direction (rad): "<<cumulative_direction/cumulative_magnitude<<std::endl;
//        std::cout<<"  direction (deg): "<<rtod( cumulative_direction/cumulative_magnitude )<<std::endl;
//        std::cout<<"  direction (180): "<<to180( rtod( cumulative_direction/cumulative_magnitude ) )<<std::endl;
        
        cumulative_direction = to180( cumulative_direction/cumulative_magnitude ); //this gives always 0 more or less
        //cumulative_direction = min_obstacle_ang;
        
        
        
#if AVOID_DEBUG_MODE
        xav = 250 + 150 * cos( dtor( cumulative_direction ) );
        yav = 250 - 150 * sin( dtor( cumulative_direction ) );
        cv::line(circleImg, cv::Point(250, 250), cv::Point(xav, yav), cv::Scalar(0, 0, 150), 2, 8, 0); //obstacle direction -> RED
#endif
        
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
        
        //update goal direction
        double goal_direction = to180( to180( rtod( atan2( goal_ls, goal_fs ) ) ) + goal_ts );
        
#if AVOID_DEBUG_MODE
        xav = 250 + 150 * cos( dtor( goal_direction ) );
        yav = 250 - 150 * sin( dtor( goal_direction ) );
        cv::line(circleImg, cv::Point(250, 250), cv::Point(xav, yav), cv::Scalar(0, 150, 0), 2, 8, 0); //obstacle direction -> GREEN
#endif
        
        
        //turn 90 degrees
        double escape_positive = to180( cumulative_direction + 120 );
        double escape_negative = to180( cumulative_direction - 120 );
        double escape_direction;
        
        //go toward the goal
        //if( std::abs( diff180( escape_positive, goal_direction ) ) > std::abs( diff180( escape_negative, goal_direction ) ) ){
        if( std::abs( escape_positive ) > std::abs( escape_negative ) ){
            escape_direction = escape_negative;
        }
        else {
            escape_direction = escape_positive;
        }
        
//        //send to motor the best direction
//        avoid_ts = escape_direction;
//        if( std::abs( escape_direction ) < 10 )
//            avoid_fs = 0.2;
//        else
//            avoid_fs = 0.0;
//        
//        if( min_obstacle_dist < 0.7 )
//            avoid_ls = -sgn<double>(min_obstacle_ang) * 0.1;
//        else
//            avoid_ls = 0.0;
        
        //avoid_ts = 0.0;
        avoid_ts = escape_direction;
        avoid_fs = std::cos( dtor( escape_direction ) );
        //avoid_ls = std::sin( dtor( escape_direction ) );
        avoid_ls = 0.0;
        
        
        
        
        
//        std::cout<<"AVIOD obstacle_direct: "<<to180( cumulative_direction )<<", min_dist: "<<min_obstacle_dist<<std::endl;
//        std::cout<<"      escape_positive: "<<escape_positive<<std::endl;
//        std::cout<<"      escape_negative: "<<escape_negative<<std::endl;
//        std::cout<<"      escape_DIRECTION: "<<escape_direction<<std::endl;
        

#if AVOID_DEBUG_MODE
        //std::cout<<"winning: "<<navigating_behavior<<", goal_ts: "<<goal_ts<<"\n";
        xav= 250 + 150 * cos(dtor( escape_direction ));
        yav= 250 - 150 * sin(dtor( escape_direction ));
        cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(150,0,0), 2, 8, 0); //escape direction -> BLUE
#endif

        
        
        if( !rel && min_obstacle_dist < AVOID_RAY){
            rel = true;
        }
        else if(rel && min_obstacle_dist > AVOID_RAY + 0.5)
            rel = false;
        
        

        avoid_disabled = wmv_get<double>("avoid.disabled");

        pthread_mutex_unlock(&memMutex);

#if AVOID_DEBUG_MODE
        //stampa il cerchio
        cv::circle(circleImg, cv::Point(250,250), 150 , cv::Scalar(255, 0, 0) , 2, 8, 0);
        
        xav = 250 + 160 * cos(0);
        yav = 250 - 160 * sin(0);
        cv::line(circleImg, cv::Point(250, 250), cv::Point(xav, yav), cv::Scalar(255, 0, 0), 2, 8, 0);
        
        if(!rel){
            cv::imshow("escape ts",circleImg);
            cv::waitKey(3);
        }
#endif

        return rel;

    }
    void motorSchema(){

        //compute avoid_fs and avoid_ls

        double pure_avoid_ts=avoid_ts;
        clear_last_command = true;

        // if(avoid_ts<-30) avoid_ts=-30;
        // else if(avoid_ts>30) avoid_ts=30;

        //avoid_disabled = true; //TO BE REMOVED...

//        if( inside_safe_box(min_obstacle_dist,min_obstacle_ang) ) {
//            //NOTE: cannot be singular becouse the angle is not given by a point-distance
//            std::cout<<"AVOID, INSIDE SAFE BOX!"<<std::endl;
//            avoid_fs = -0.3 * std::cos( dtor(min_obstacle_ang) ) + 0.2;
//            //avoid_fs = -0.2 * std::cos( dtor(min_obstacle_ang) );
//            avoid_ls = -0.2 * std::sin( dtor(min_obstacle_ang) );
//        } 

        if(avoid_ts<-15) avoid_ts=-15;
        else if(avoid_ts>15) avoid_ts=15;

        if(avoid_fs>0.1) avoid_fs=0.1;
        //else if(avoid_fs<0) avoid_fs=0;
        else if(avoid_fs<-0.1) avoid_fs=-0.1;

        if(avoid_ls>0.1) avoid_ls=0.1;
        else if(avoid_ls<-0.1) avoid_ls=-0.1;

        pthread_mutex_lock(&memMutex);

        //updateRtm(min_obstacle_dist,AVOID_RAY,SAFETY_RAY);
        updateRtm(min_obstacle_dist,SAFETY_RAY,AVOID_RAY);
        this->setBehaviourRtm(0.1);
        
//        std::cout<<"AVOID rtm: "<<getRtm()<<std::endl;
//        //std::cout<<"AVOID: min_obs: "<<min_obstacle_ang<<", "<<min_obstacle_dist<<"\n";
//        if(!avoid_disabled)
//            std::cout<<"AVOID (enabled), ts: "<<avoid_ts<<",fs: "<<avoid_fs<<",ls: "<<avoid_ls<<"\n";
//        else
//            std::cout<<"AVOID (disabled), ts: "<<avoid_ts<<",fs: "<<avoid_fs<<",ls: "<<avoid_ls<<"\n";

        //avoid compete
        wmv_compete<double>("engineStream","engine.ts", avoid_ts);
        wmv_compete<double>("engineStream","engine.fs", avoid_fs);
        wmv_compete<double>("engineStream","engine.ls", avoid_ls);

        pthread_mutex_unlock(&memMutex);


#if AVOID_DEBUG_MODE

//        double xav=250+150*sin(-dtor(pure_avoid_ts));
//        double yav=250-150*cos(-dtor(pure_avoid_ts));
//        double xrob=250+150*sin(dtor(0));
//        double yrob=250-150*cos(dtor(0));
//
//        std::stringstream ss;
//        ss<<avoid_fs;
//
//        cv::putText(circleImg, ss.str().c_str() , cv::Point(10,30), 150, 1, cv::Scalar(0, 255, 0) , 2, 8, false );
//        cv::line(circleImg, cv::Point(250,250), cv::Point(xav,yav), cv::Scalar(0,255,0), 2, 8, 0);
//        cv::line(circleImg, cv::Point(250,250), cv::Point(xrob,yrob), cv::Scalar(0,0,255), 2, 8, 0);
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
    double to360(int n){
        double rest = n%360;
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
    
    template<class T>
    std::string get_subsumed(std::string var, T &subsumed_value){
        
        subsumed_value = T();
        
        std::string navigating_behavior = WMV.owner(var); //assume that who controls the ts controls the robot motion
        
        std::cout<<"   owner of "<<var<<" is "<<navigating_behavior<<std::endl;
        //avoid compete to variables... if avoid is winning
        if( instance2vector(navigating_behavior)[0] == "avoid"){
            
            //get the second contender
            std::vector<WM_value> contVec = WMV.candidates(var);
            std::cout<<"   candidates "<<contVec.size()<<std::endl;
            //std::unordered_map<std::string,double> valMap = wmv_get<std::unordered_map<std::string,double>>("engine.ts.values");
            double max_emph = 0;
            std::string max_instance = "";
            for(int i=0; i<contVec.size(); i++){
                //std::cout<<"comp: "<<contVec[i]<<"\n";
                if(instance2vector(contVec[i].instance)[0]!="avoid"){
                    std::vector<WM_node *> app_nodes = WM->getNodesByInstance(contVec[i].instance);
                    if(app_nodes.size()!=0 && app_nodes[0]->isWorking() && app_nodes[0]->emphasis() > max_emph){
                        max_emph = app_nodes[0]->emphasis();
                        subsumed_value = *( (T*) contVec[i].value );
                        max_instance = contVec[i].instance;
                        
                        std::cout<<"      new best: "<<subsumed_value<<std::endl;
                    }
                }
            }
            
            if(max_instance != "")
                return max_instance;
            
        }
        else{
            subsumed_value = WMV.get<T>(var);
            return navigating_behavior;
        }
        
        //no instance is subsumed in this row
        return "";
        
    }
    

protected:
#if AVOID_DEBUG_MODE
    cv::Mat circleImg;
#endif

    double free_dist;

    double min_obstacle_dist;
    double min_obstacle_ang;
    
    std::string goal_behavior;
    double goal_ts;
    double goal_fs;
    double goal_ls;

    double avoid_area;

    double avoid_ts;
    double avoid_fs;
    double avoid_ls;
    
    Random rnd;
    int rnd_escape;
    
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
