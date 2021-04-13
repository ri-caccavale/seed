/* 
 * File:   vrep_IOBehaviour.h
 * Author: hargalaten
 *
 * Created on 26 novembre 2015, 11.07
 */

#ifndef VREP_IOBEHAVIOUR_H
#define	VREP_IOBEHAVIOUR_H

#include "../../seed.h"
#include "../learn/learn_header.h"
    
#include "sensor_msgs/LaserScan.h"
#include "sensor_msgs/PointCloud2.h"
#include <visualization_msgs/Marker.h>

#include "std_msgs/String.h"
#include "ros/ros.h"


#ifdef	__cplusplus
extern "C" {
#endif



#define RED 16711680
#define YELLOW 16776960
#define GREEN 65280
#define BLUE 255
#define ORANGE 16753920
#define PINK 16761035
#define BROWN 10824234
#define MAX_SONAR_RANGE 3
#define MAX_BLOB_RANGE 10
#define BLOBNEAR 2
#define BLOBREACHED 1.6 //1 //pre v-rep
#define MAX_SPEED 0.4
#define SAY_SPEED 0.1

//class IOBehaviour : public Behaviour{
//public:
//    void exit(){
//        //std::cout<<getName()<<" EXITED\n";
//    }
//    void start(){
//        std::cout<<"SYSTEM: "<<getName()<<" on!\n";
//    };
//};

//class InputStreamBehaviour : public IOBehaviour{
//public:   
//    InputStreamBehaviour(std::string instance){
//        setName(instance2vector(instance)[0]);
//        setInstance(instance);
//        setRtm(QUIESCENCE);
//        reqStream="requestStream";
//    }
//    bool perceptualSchema(){
//        
//        //std::cin>>input;
//        std::getline(std::cin,input);
//        importance=0;
//        while(input[input.size()-1]=='!'){
//            input.erase(input.size()-1);
//            importance++;
//        }
//        return true;
//    }
//    void motorSchema(){
//        WM_node *son;
//        WM_node *req;
//        
////        std::cout<< "SYSTEM: " << input << "\n";
//        
//        pthread_mutex_lock(&memMutex);
//        if(WM!=NULL)
//            if((req=WM->getNodesByInstance(reqStream)[0]) != NULL){
//                son=req->addSon(input);
//                //son->ltMagnitude+=importance;
//                addContribution("in",son->instance,importance);
//            }
//            else
//                std::cout<<"SYSTEM: no requestStream!\n";
//        pthread_mutex_unlock(&memMutex);
//        
//    }
//protected:
//    std::string input;
//    int importance;
//    std::string reqStream;
//};

//std::string ros_input;
//
//void ros_input_callback(const std_msgs::String::ConstPtr& msg){
//    ros_input = msg->data;
//}
//
//
//class RosStreamBehaviour : public IOBehaviour{
//public:   
//    RosStreamBehaviour(std::string instance){
//        setName(instance2vector(instance)[0]);
//        setInstance(instance);
//        setRtm(QUIESCENCE);
//        
////        if ( agentName!="" )
////            sb=nh.subscribe(agentName + "/seed_stream", 0, ros_input_callback);
////        else
//            sb=nh.subscribe("seed_stream", 0, ros_input_callback);
//        
//    }
//    bool perceptualSchema(){
//        //std::cin>>input;
//        pthread_mutex_lock(&memMutex);
//        ros::spinOnce();
//        pthread_mutex_unlock(&memMutex);
//        
//        if(ros_input == "")
//            return false;
//        
//        importance=0;
//        while(ros_input[ros_input.size()-1]=='!'){
//            ros_input.erase(ros_input.size()-1);
//            importance++;
//        }
//        return true;
//    }
//    void motorSchema(){
//        WM_node *son;
//        WM_node *req;
//        
//        //std::cout<< "SYSTEM: " << input << "\n";
//        
//        pthread_mutex_lock(&memMutex);
//        if(WM!=NULL){
//            if((req=WM->getNodesByInstance( this->getInstance() )[0]) != NULL){
//                
//                if(req->son.size()!=0)
//                    remove(req->son[0]);
//                
//                son=req->addSon(ros_input);
//                //son->ltMagnitude+=importance;
//            }
//            else
//                std::cout<<"SYSTEM: no requestStream!\n";
//        }
//        pthread_mutex_unlock(&memMutex);
//        ros_input="";
//        
//    }
//protected:
//    int importance;
//    ros::NodeHandle nh;
//    ros::Subscriber sb;
//};


class Ranger_device {
public:
    Ranger_device(double a, double x, double y, std::string name){
        angle = a;
        tx=x;
        ty=y;
        id=name;
    };
    double angle;
    std::string id;
    double tx, ty;
};

double vrep_sonar [8];
double vrep_sonar_angles [8];

void vrep_sonar_callback(const std_msgs::String::ConstPtr& msg){
    std::string sonarInstance(msg->data);

    std::replace( sonarInstance.begin(), sonarInstance.end(), ',', '.');
    std::replace( sonarInstance.begin(), sonarInstance.end(), '_', ',');

    //std::cout<<"vrep: "<<sonarInstance<<"\n";

    std::vector <std::string> sonarVect = instance2vector(sonarInstance);

//    //std::cout<<"seed: (";
//    for(int i=0; i<sonarVect.size()-1; i++) {
//        vrep_sonar[i] = atof(sonarVect[i+1].c_str());
//        //std::cout<<vrep_sonar[i]<<",";
//    }
//    //std::cout<<")\n";

    //std::cout<<"seed: (";
    int j = 1;
    for(int i=0; i<8; i++) {
        vrep_sonar[i] = atof(sonarVect[j].c_str());
        //std::cout<<vrep_sonar[i]<<",";
        vrep_sonar_angles[i] = atof(sonarVect[j+1].c_str());
        //std::cout<<vrep_sonar_angles[i]<<",";
        j += 2;
    }
    //std::cout<<")\n";
}

class SonarStreamBehaviour : public IOBehaviour{
public:
    SonarStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        //sb=nh.subscribe("/vrep/omnirob/fore_laser", 0, vrep_sonar_callback);
        sb=nh.subscribe("/vrep/omnirob/proximity", 0, vrep_sonar_callback);

        sonar.push_back( new Ranger_device(-90,0,-0.25,"L4") );
        sonar.push_back( new Ranger_device(-75,0.55,-0.15,"L3") );
        sonar.push_back( new Ranger_device(-45,0.55,-0.1,"L2") );
        sonar.push_back( new Ranger_device(-15,0.55,-0.05,"L1") );
        sonar.push_back( new Ranger_device(15,0.55,0.05,"R1") );
        sonar.push_back( new Ranger_device(45,0.55,0.1,"R2") );
        sonar.push_back( new Ranger_device(75,0.55,0.15,"R3") );
        sonar.push_back( new Ranger_device(90,0,0.25,"R4") );
    }

    bool perceptualSchema(){

        std::stringstream ss;
        minSonar=MAX_SONAR_RANGE+1;

        ros::spinOnce();

        pthread_mutex_lock(&memMutex);

        int count;
        count = wmv_get<double>("sonar.count");

        for(int i=0;i<count;i++){
            ss<<"sonar"<<i;
            wmv_set<double>(ss.str(),vrep_sonar[i]);

            wmv_set<double>(ss.str() + ".a",vrep_sonar_angles[i]);

            //occhio che il sonar può uscire negativo -.-"
            if(vrep_sonar[i]<minSonar && vrep_sonar[i]>=0) minSonar=vrep_sonar[i];
            ss.str("");
            //std::cout<<vrep_sonar[i]<<", ";
            //std::cout<<ss.str()<<": "<<sonar[i]<<"\n";
        }
        //std::cout<<"---\n";

        wmv_set<double>("sonar.globalMin",minSonar);

        pthread_mutex_unlock(&memMutex);

        return true;
    }
    void motorSchema(){

        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //aggiorno il ritmo in base al sonar più basso
        //updateRtm(minSonar,MAX_SONAR_RANGE,0);
        setRtm(0.1);
        pthread_mutex_unlock(&memMutex);

    }
    void start(){
        int count;
        std::stringstream ss;
        std::cout<<"SYSTEM sonarStream (vrep) on!\n";
        pthread_mutex_lock(&memMutex);
        count=sonar.size();
        wmv_set<double>("sonar.count",count);
        for(int i=0;i<count;i++){
            ss<<"sonar"<<i<<".sin";
            wmv_set<double>(ss.str(),sin(dtor(sonar[i]->angle)));
            ss.str("");
            ss<<"sonar"<<i<<".cos";
            wmv_set<double>(ss.str(),cos(dtor(sonar[i]->angle)));
            ss.str("");

            ss<<"sonar"<<i<<".tx";
            wmv_set<double>(ss.str(),sonar[i]->tx);
            ss.str("");
            ss<<"sonar"<<i<<".ty";
            wmv_set<double>(ss.str(),sonar[i]->ty);
            ss.str("");

            ss<<"sonar"<<i<<".name";
            wmv_set<std::string>(ss.str(),sonar[i]->id);
            ss.str("");
        }
        pthread_mutex_unlock(&memMutex);
    };
private:
    std::vector<Ranger_device *> sonar;
    double minSonar;
    ros::NodeHandle nh;
    ros::Subscriber sb;
};

double vrep_x,vrep_y,vrep_yaw;

////POSE received as String
//void vrep_str_pose_callback(const std_msgs::String::ConstPtr& msg){
//    std::string pose(msg->data);
//
//    //std::cout<<"pose-cb: "<<pose<<"\n";
//    
//    std::string sx,sy,syaw;
//    std::replace( pose.begin(), pose.end(), ',', '.');
//    std::replace( pose.begin(), pose.end(), '_', ',');
//    
//    //std::cout<<"vrep: "<<sonarInstance<<"\n";
//    
//    std::vector < std::string > poseVect = instance2vector(pose);
//    
//    if (poseVect.size() == 4) {
//        
//        sx = instance2vector(pose)[1].c_str();
//        std::replace( sx.begin(), sx.end(), '.', ',');
//        sy = instance2vector(pose)[2].c_str();
//        std::replace( sy.begin(), sy.end(), '.', ',');
//        syaw = instance2vector(pose)[3].c_str();
//        std::replace( syaw.begin(), syaw.end(), '.', ',');
//        
//        double x = atof(sx.c_str());
//        double y = atof(sy.c_str());
//        double yaw = atof(syaw.c_str());
//        std::cout << "STRINGpose: " <<x<<" "<<y<<" "<<rtod(yaw)<<"\n";
//    }
//    
//    //std::cout<<")\n";
//}

//POSE received as PoseStamped
void vrep_pose_callback(const geometry_msgs::PoseStamped::ConstPtr msg){
    vrep_x = msg->pose.position.x;
    vrep_y = msg->pose.position.y;
    tf::Quaternion q(
        msg->pose.orientation.x,
        msg->pose.orientation.y,
        msg->pose.orientation.z,
        msg->pose.orientation.w);
    tf::Matrix3x3 m(q);
    double r,p,y;
    m.getRPY(r,p,y);
    vrep_yaw = y;
    //std::cout << "pose: " <<vrep_x<<" "<<vrep_y<<" "<<rtod(vrep_yaw)<<"\n";
    //std::cout << " ori: " <<rtod(r)<<" "<<rtod(p)<<" "<<rtod(vrep_yaw)<<"\n";
}

std::string vrep_arm_status;

void vrep_arm_status_callback(const std_msgs::String::ConstPtr& msg){
    vrep_arm_status = msg->data;
}


typedef struct object_with_position {
    std::string name;
    double x;
    double y;
    double z;
} object_with_position;

std::vector<object_with_position> vrep_graspables;

void vrep_graspable_callback(const std_msgs::String::ConstPtr& msg){
    std::vector<std::string> vec = instance2vector(msg->data);
    vrep_graspables.clear();
    for(auto i=1; i<vec.size(); i++){
        object_with_position new_obj;
        new_obj.name = instance2vector(vec[i])[1];
        new_obj.x = atof(instance2vector(vec[i])[2].c_str());
        new_obj.y = atof(instance2vector(vec[i])[3].c_str());
        new_obj.z = atof(instance2vector(vec[i])[4].c_str());
        
        vrep_graspables.push_back(new_obj);
    }
}

class EngineStreamBehaviour : public IOBehaviour{
public:
    EngineStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        pb_fs = nh.advertise<std_msgs::Float32>("/vrep/omnirob/fs", 1000);
        pb_ls = nh.advertise<std_msgs::Float32>("/vrep/omnirob/ls", 1000);
        pb_ts = nh.advertise<std_msgs::Float32>("/vrep/omnirob/ts", 1000);
        
        pb_arm = nh.advertise<std_msgs::String>("/vrep/iiwa/target", 1000);
        
//        sb_str_pose=nh.subscribe("/vrep/omnirob/string_pose", 0, vrep_str_pose_callback);
        sb_pose=nh.subscribe("/vrep/omnirob/pose", 0, vrep_pose_callback);
        
        sb_arm=nh.subscribe("/vrep/iiwa/status", 0, vrep_arm_status_callback);
        
        vrep_arm_status = "idle";
        
        old_arm_target = "";
        
        skip = 0;
    }
    bool perceptualSchema(){
        
        //robot.Read();
        //robotWorld.Read();
        ros::spinOnce();
        
        collide=0;//=engine.GetStall();
        
        pthread_mutex_lock(&memMutex);
        
        minSonar=wmv_get<double>("sonar.globalMin");
        //updateRtm(minSonar,5,0);
        //std::cout<<"minSonar: "<<minSonar<<"\n";
        setRtm(0.01);
        //setBehaviourRtm(0.1);
        
        if(dead())
            return false;
        
        fs = wmv_solve<double>("engine.fs");
        ls = wmv_solve<double>("engine.ls");
        ts = wmv_solve<double>("engine.ts");
        
//        if(skip > 100){
//            skip = 0;
//            std::cout<<ansi::yellow << "COMMANDS: " <<fs<<" "<<ls<<" "<<ts<<", FROM: "<<WMV.owner("engine.ts")<<ansi::end<<std::endl;
//        }
//        skip++;
        
        //azzera il vincitore
        //WM->getNodesByInstance(this->getInstance())[0]->winner="";
        if( wmv_get<bool>("joyStream") && wmv_get<bool>("joyStream.command") ){

            //if( wmv_get<bool>("joyStream.command") )
            //    std::cout<<"learn, ts: "<<ts<<" fs: "<<fs<<"\n";

            learn("engine.fs");
            learn("engine.ls");
            learn("engine.ts");
        }
        
        if(collide)
            wmv_set<double>("engine.collide",1);
        else
            wmv_set<double>("engine.collide",0);
        
        //current robot pose
        wmv_set<double>("engine.x",vrep_x);               //+(cos(dtor(ts))*fs));
        wmv_set<double>("engine.y",vrep_y);               //+(sin(dtor(ts))*fs));
        wmv_set<double>("engine.yaw",rtod(vrep_yaw));     //+atan2(sin(dtor(ts)),cos(dtor(ts)))));
        
        //current arm status
        wmv_set<std::string>("arm.status",vrep_arm_status);

        //current graspable objects RELATIVE positions
        for(auto i=0; i<vrep_graspables.size(); i++){
            wmv_set<double>(vrep_graspables[i].name + ".x", vrep_graspables[i].x);
            wmv_set<double>(vrep_graspables[i].name + ".y", vrep_graspables[i].y);
            wmv_set<double>(vrep_graspables[i].name + ".z", vrep_graspables[i].z);
        }
        
        pthread_mutex_unlock(&memMutex);
        
        return true;
    }
    void motorSchema(){
        
        std_msgs::Float32 fsMsg, lsMsg, tsMsg;
        
        //std::cout<<"ENGINE: ts: "<<ts<<",fs: "<<fs<<"\n";
        //questo lock è solo per evitare segFault quando si rimuove alive
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //se non sono andato a sbattere eseguo il comando
        if(!collide){
            fsMsg.data = fs;
            lsMsg.data = ls;
            tsMsg.data = dtor(ts);
        }
        //altrimenti vado indietro fino a liberarmi
        else{
            fsMsg.data = -0.1;
            lsMsg.data = 0.0;
            tsMsg.data = dtor(0);
        }
        
        pb_fs.publish(fsMsg);
        pb_ls.publish(lsMsg);
        pb_ts.publish(tsMsg);
        
        
        //arm command: "ACTION TARGET LOCATION", currently, ACTION is always "move"
        std::string arm_target = wmv_solve<std::string>("arm.target",false);
        if(arm_target != "" && arm_target != old_arm_target){
            std_msgs::String tarMsg;
            tarMsg.data = arm_target;
            pb_arm.publish(tarMsg);
            std::cout<<ansi::cyan<<" ROBOT ARM, new target: "<<arm_target<<ansi::end<<std::endl;
            old_arm_target = arm_target;
        }
//        else{
//            std_msgs::String tarMsg;
//            //tarMsg.data = "idle";
//            tarMsg.data = "";
//            pb_arm.publish(tarMsg);
//        }
                
        
        //std::cout<<"("<<fsMsg.data<<", "<<tsMsg.data<<")\n";
        pthread_mutex_unlock(&memMutex);
        
    }
    void start(){
            pthread_mutex_lock(&memMutex);
            // i range delle variabili sono usati pers timare l'errore in fase di apprendimentoS
            wmv_set<double>("engine.ts.range",60); //ts è compreso tra -30 e 30
            wmv_set<double>("engine.fs.range",0.6); //fs è compreso tra 0.4 e -0.2
            pthread_mutex_unlock(&memMutex);
            //std::cout<<getName()<<" EXITED\n";
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        //engine.SetSpeed(0,0);
        pthread_mutex_unlock(&memMutex);
        //std::cout<<getName()<<" EXITED\n";
    }
protected:
    bool collide;
    double fs;
    double ls;
    double ts;
    double minSonar;
    ros::NodeHandle nh;
    ros::Publisher pb_fs, pb_ls, pb_ts, pb_arm;
    ros::Subscriber sb_pose, sb_arm, sb_str_pose;
    
    std::string old_arm_target;

    int skip;
};

typedef struct colorBlob {
    std::string color;
    double range;
    double x;
    double y;
} colorBlob;

std::vector <colorBlob> vrep_blob;
pthread_mutex_t vrepBlobMutex = PTHREAD_MUTEX_INITIALIZER;


void vrep_blob_callback(const std_msgs::String::ConstPtr& msg){
    std::string pose(msg->data);

    std::replace( pose.begin(), pose.end(), ',', '.');
    std::replace( pose.begin(), pose.end(), '_', ',');
    
    //std::cout<<"blob from vrep: "<<pose<<"\n";

    pthread_mutex_lock(&vrepBlobMutex);
    vrep_blob.clear();
    
    std::vector < std::string > blobVect = instance2vector(pose);

    for(int i=1; i<blobVect.size(); i++){
        
        colorBlob app;
        app.color = instance2vector(blobVect[i])[1];
        //app.range = atof(instance2vector(blobVect[i])[2].c_str());
        //app.x = atof(instance2vector(blobVect[i])[3].c_str());
        //app.y = atof(instance2vector(blobVect[i])[4].c_str());
        
        app.range = ston(instance2vector(blobVect[i])[2]);
        app.x = ston(instance2vector(blobVect[i])[3]);
        app.y = ston(instance2vector(blobVect[i])[4]);
        
        //std::cout<<"\t color: "<<app.color<<"\n";
        //std::cout<<"\t range: "<<app.range<<"\n";
        //std::cout<<"\t x: "<<app.x<<"\n";
        //std::cout<<"\t y: "<<app.y<<"\n";
        
        vrep_blob.push_back(app);
    }
    pthread_mutex_unlock(&vrepBlobMutex);

    //std::cout<<")\n";
}

class BlobStreamBehaviour : public IOBehaviour{
public:
    BlobStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        sb=nh.subscribe("/vrep/omnirob/blobCamera", 0, vrep_blob_callback);
    }
    bool perceptualSchema(){
        
        int i;
        std::stringstream ss;
        std::string colorName;
        min=15;
        
        //robot.Read();
        //robotWorld.Read();
        ros::spinOnce();
        
        pthread_mutex_lock(&memMutex);
        
        if(dead())
            return false;
        
        //azzera la presenza dei colori ad ogni ciclo
        wmv_set<double>("red.present",0);
        wmv_set<double>("blue.present",0);
        wmv_set<double>("green.present",0);
        wmv_set<double>("yellow.present",0);
        wmv_set<double>("orange.present",0);
        wmv_set<double>("pink.present",0);
        wmv_set<double>("brown.present",0);
        
        wmv_set<double>("red.near",0);
        wmv_set<double>("blue.near",0);
        wmv_set<double>("green.near",0);
        wmv_set<double>("yellow.near",0);
        wmv_set<double>("orange.near",0);
        wmv_set<double>("pink.near",0);
        wmv_set<double>("brown.near",0);
        
        wmv_set<double>("red.reached",0);
        wmv_set<double>("blue.reached",0);
        wmv_set<double>("green.reached",0);
        wmv_set<double>("yellow.reached",0);
        wmv_set<double>("orange.reached",0);
        wmv_set<double>("pink.reached",0);
        wmv_set<double>("brown.reached",0);

        pthread_mutex_lock(&vrepBlobMutex);

        wmv_set<double>("blob.count", vrep_blob.size());
        //std::cout<<"blobCount: "<<vrep_blob.size()<<"\n";
        
        for(i=0;i<vrep_blob.size();i++)
        {
            //esporta le proprietà dei blob rilevati 
            ss<<"blob["<<i<<"]";
            wmv_set<std::string>(ss.str()+".color", vrep_blob[i].color);
            wmv_set<double>(ss.str()+".range", vrep_blob[i].range);
            wmv_set<double>(ss.str()+".x", vrep_blob[i].x * 80);
            wmv_set<double>(ss.str()+".y", vrep_blob[i].y);
            //std::cout<<vrep_blob[i].color<<": "<<vrep_blob[i].range<<" (stream)\n";
            //std::cout<<vrep_blob[i].color<<", pos: "<<vrep_blob[i].x<<"\n";
            
            //trova il blob minimo
            if(vrep_blob[i].range<min)
                min=vrep_blob[i].range;
            
            //il colore è presente
            wmv_set<double>(vrep_blob[i].color+".present",1);
            
            //il colore è vicino
            if(vrep_blob[i].range <= BLOBNEAR)
                wmv_set<double>(vrep_blob[i].color+".near",1);
            
            //il colore è stato raggiunto
            if(vrep_blob[i].range <= BLOBREACHED)
                wmv_set<double>(vrep_blob[i].color+".reached",1);
            ss.str("");
                
        }

        vrep_blob.clear();
        //std::cout<<"blobCount: "<<vrep_blob.size()<<"\n";
        
        pthread_mutex_unlock(&vrepBlobMutex);

        //per evitare che durante il PLACE in vrep il robot smetta di vedere l'oggetto che prende
        std::string moving=wmv_get<std::string>("blob.moving");
        if (moving!="null"){
            std::cout<<moving<<"is moving!\n";
            wmv_set<double>(moving+".reached",1);
            wmv_set<double>(moving+".near",1);
            wmv_set<double>(moving+".present",1);
        }
        
        pthread_mutex_unlock(&memMutex);
        
        return true;
        
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        
        if(dead())
            return;
        
        updateRtm(min,MAX_BLOB_RANGE,1);
        pthread_mutex_unlock(&memMutex);
        
    }
    void start(){
        pthread_mutex_lock(&memMutex);

        wmv_set<std::string>("blob.moving","null");
        //non so perche ma non funziona getWidth
//        perception["blob.width"]=blob.GetWidth();
        wmv_set<double>("blob.width",80.0);

        pthread_mutex_unlock(&memMutex);
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        
        //azzera la presenza dei colori
        wmv_set<double>("red.present",0);
        wmv_set<double>("blue.present",0);
        wmv_set<double>("green.present",0);
        wmv_set<double>("yellow.present",0);
        wmv_set<double>("orange.present",0);
        wmv_set<double>("pink.present",0);
        wmv_set<double>("brown.present",0);
        
        wmv_set<double>("red.near",0);
        wmv_set<double>("blue.near",0);
        wmv_set<double>("green.near",0);
        wmv_set<double>("yellow.near",0);
        wmv_set<double>("orange.near",0);
        wmv_set<double>("pink.near",0);
        wmv_set<double>("brown.near",0);
        
        wmv_set<double>("red.reached",0);
        wmv_set<double>("blue.reached",0);
        wmv_set<double>("green.reached",0);
        wmv_set<double>("yellow.reached",0);
        wmv_set<double>("orange.reached",0);
        wmv_set<double>("pink.reached",0);
        wmv_set<double>("brown.reached",0);
        
        pthread_mutex_unlock(&memMutex);
        
        //std::cout<<getName()<<" EXITED\n";
    }
protected:
    double min;
    ros::NodeHandle nh;
    ros::Subscriber sb;
};



//GET LASER READINGS FROM COPPELIASIM (V-REP)

//number of lidars to read
#define NUMBER_OF_LIDAR 2

class LaserStreamBehaviour : public IOBehaviour{
public:
    LaserStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        //sb=nh.subscribe("/vrep/omnirob/proximity", 0, vrep_sonar_callback);

        std::string topic_name;
        
        topic_name = "/vrep/omnirob/lidar";

        std::stringstream ss;

        for(int l=0; l<NUMBER_OF_LIDAR; l++ ){
            ss<<topic_name<<(l+1)<<"/points";
            sb[l]=nh.subscribe<sensor_msgs::PointCloud2>(ss.str(),0, boost::bind(&LaserStreamBehaviour::laser_callback, this, _1, l ) );
            ss.str("");
        }

        pb1 = nh.advertise<sensor_msgs::LaserScan>(topic_name, 1000);
        
        
        //pb2 = nh.advertise<sensor_msgs::LaserScan>("/vrep/romolo/laser", 1000);

        marker_pub = nh.advertise<visualization_msgs::Marker>("obstacles", 1000); //test

    }
    
    void laser_callback(const sensor_msgs::PointCloud2::ConstPtr& msg, int l){
        ros_laser[l] = *msg;
    }
    
    void add_laser(sensor_msgs::PointCloud2 ls, std::string frame){

        geometry_msgs::PointStamped p_in,p_out;
        
        double max_laser_range = 4.8; //is 5m in Coppeliasim
        

        //std::cout<<frame<<" -> "<<ls.data.size()<<std::endl;

        //wait for transform with map (NOTE: the mutex must be unlocked!)
        if ( !laser_listener.waitForTransform("/base_link", frame, ros::Time(0), ros::Duration(0.01)) ){
            
            // std::cout<<"WARNING: tf between /base_link and "<<frame<<" not found!"<<std::endl;
            return;
        }

        //avoid seg-fault if lasers are void
        if ( ls.data.size() == 0 ){
            //std::cout<<"WARNING: no range faund for frame "<<frame<<std::endl;
            return;
        }

        
        int i = 0;
        while(i < ls.data.size()){

            //std::cout<<i<<":"<<ls.ranges[i]<<", ";

//            //filter out isolated points (range diff more than 5cm)
//            if( std::abs(ls.ranges[i]-ls.ranges[i-1])>=0.05 &&
//                std::abs(ls.ranges[i]-ls.ranges[i+1])>=0.05 )
//                continue;
            
            p_in.header.frame_id = frame;
            
            p_in.point.x = bytes2float( ls.data[i], ls.data[i+1], ls.data[i+2], ls.data[i+3] );
            i+=4;
            
            p_in.point.y = bytes2float( ls.data[i], ls.data[i+1], ls.data[i+2], ls.data[i+3] );
            i+=4;
            
            p_in.point.z = bytes2float( ls.data[i], ls.data[i+1], ls.data[i+2], ls.data[i+3] );
            i+=4;
            
            //do not add max sensor readings
            if( std::sqrt( p_in.point.x*p_in.point.x + p_in.point.y*p_in.point.y ) > max_laser_range  )
                continue;

            laser_listener.transformPoint("/base_link",ros::Time(0),p_in,frame,p_out);

            seed_laser.push_back( Point3d( p_out.point.x, p_out.point.y ) );
        }
        // std::cout<<std::endl;
    }
    std::vector< Point3d > transform_points(std::vector< Point3d > vec, std::string in_frame, std::string out_frame){

        std::vector< Point3d > res;

        geometry_msgs::PointStamped p_in,p_out;


        //laser_listener.waitForTransform(in_frame, out_frame, ros::now, ros::Duration(0.5));


        //wait for transform with map (NOTE: the mutex must be unlocked!)
        if ( !laser_listener.waitForTransform(in_frame, out_frame, ros::Time(0), ros::Duration(0.01)) ){
            return res;
        }

        for(auto i=0; i<vec.size(); i++){

            p_in.header.frame_id = in_frame;
            p_in.point.x = vec[i].x;
            p_in.point.y = vec[i].y;
            p_in.point.z = vec[i].z;

            laser_listener.transformPoint(out_frame,ros::Time(0),p_in,in_frame,p_out);

            res.push_back( Point3d( p_out.point.x, p_out.point.y, p_out.point.z ) );
        }
        return res;
    }
    
    float bytes2float(uchar b0, uchar b1, uchar b2, uchar b3){
        float f;
        //uchar b[] = {b3, b2, b1, b0};
        uchar b[] = {b0, b1, b2, b3};
        memcpy(&f, &b, sizeof(f));
        return f;
    }
    
    void rviz_plot_points( std::vector< Point3d > vec ){

        geometry_msgs::Point p;

        visualization_msgs::Marker markers;
        
        markers.header.frame_id = "/base_link";
        markers.header.stamp = ros::Time::now();
        markers.ns = "obstacles";
        markers.action = visualization_msgs::Marker::ADD;
        markers.pose.orientation.w = 1.0;

        markers.id = 0;

        markers.type = visualization_msgs::Marker::POINTS;

        // POINTS markers use x and y scale for width/height respectively
        markers.scale.x = 0.1;
        markers.scale.y = 0.1;

        // Points are green
        markers.color.g = 0.5f;
        markers.color.a = 1.0;

        for(auto i=0; i<vec.size(); i++){

            p.x = vec[i].x;
            p.y = vec[i].y;
            p.z = vec[i].z;

            markers.points.push_back(p);

        }

        marker_pub.publish(markers);
    }

    bool perceptualSchema(){

        std::stringstream ss;

        seed_laser.clear();
        
        ros::spinOnce();
        
        for(int l=0; l<NUMBER_OF_LIDAR; l++ ){
            ss<<"/SICK_S300_fast"<<(l+1);
            add_laser(ros_laser[l],ss.str());
            ss.str("");

        }
        
        pthread_mutex_lock(&memMutex);

        //all detected points
        wmv_set< std::vector<Point3d> >("laser.points", seed_laser);

        //get obstacles from detected points: no-robot no-cart points
        std::vector<Point3d> seed_obstacles;

        for(auto i=0; i<seed_laser.size(); i++){
            seed_obstacles.push_back(seed_laser[i]);
        }

        wmv_set< std::vector<Point3d> >("laser.obstacles", seed_obstacles);

        rviz_plot_points( wmv_get< std::vector<Point3d> >("laser.obstacles") );
        
        pthread_mutex_unlock(&memMutex);
        
        return true;
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //aggiorno il ritmo in base al sonar più basso
        //updateRtm(minSonar,MAX_SONAR_RANGE,0);
        setRtm(0.01);
        pthread_mutex_unlock(&memMutex);
        
    }
    void start(){
        int laser_count = 684;
        pthread_mutex_lock(&memMutex);

        wmv_set<double>("laser.count",laser_count*2);

        pthread_mutex_unlock(&memMutex);
    };


    float trSign(Point3d p1, Point3d p2, Point3d p3)
    {
        return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
    }

    bool PointInTriangle (Point3d pt, Point3d v1, Point3d v2, Point3d v3)
    {
        bool b1, b2, b3;

        b1 = trSign(pt, v1, v2) < 0.0f;
        b2 = trSign(pt, v2, v3) < 0.0f;
        b3 = trSign(pt, v3, v1) < 0.0f;

        return ((b1 == b2) && (b2 == b3));
    }


private:
    ros::NodeHandle nh;
    ros::Subscriber sb[NUMBER_OF_LIDAR];

    ros::Publisher pb1;
    tf::TransformBroadcaster laser_broadcaster;

    tf::TransformListener laser_listener;
    tf::StampedTransform laser2base_transform;

    sensor_msgs::PointCloud2 ros_laser[NUMBER_OF_LIDAR];

    std::vector< Point3d > seed_laser;

    //test
    ros::Publisher marker_pub;

    Point3d l1,l2,v1,v2;
};


#ifdef	__cplusplus
}
#endif

#endif	/* VREP_IOBEHAVIOUR_H */

