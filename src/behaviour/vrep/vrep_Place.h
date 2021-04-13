/*
 * File:   vrep_Place.h
 * Author: hargalaten
 *
 * Created on 16 dicembre 2015, 13.04
 */

#ifndef VREP_PLACE_H
#define	VREP_PLACE_H

#include "../../seed_header.h"

#define RED 16711680
#define YELLOW 16776960
#define GREEN 65280
#define BLUE 255
#define ORANGE 16753920
#define PINK 16761035
#define BROWN 10824234
#define ATHAND 0.2//0.4
#define WAIT_TIME 3 //seconds
#define BLOBREACHED_PLACE 2
#define CLOSE 1

bool armGoal=false;

bool armMoving=false;

void vrep_arm_callback(const std_msgs::String::ConstPtr& msg){
    std::string app(msg->data);

    if(armMoving && app == "done"){
        armGoal=true;
        std::cout<<"armStatus: "<<app<<"\n";
    }
}



//QUESTA FUNZIONE È UN POCO PEZZOTTA (...troppo pezzotta -.-")

class PlaceBehaviour : public Behaviour{
public:
    PlaceBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        if(instance2vector(getInstance())[3]=="ground")
            setColor("blue");
        else
            setColor(instance2vector(instance)[2]);

        avoidanceDisabled=false;

        //di base non controllo il braccio
        armMoving = false;
        armControl =false;

        pb = nh.advertise<std_msgs::String>("/vrep/omnirob/arm_target", 1000);

        sb=nh.subscribe("/vrep/omnirob/arm_status", 0, vrep_arm_callback);

        wmv_set<double>("knapsack.void",1);
        std::cout<<"vrep-place\n";

    }
    bool perceptualSchema(){

        std::stringstream ss;
        bool rel=false;
        int present;
        double appColor,blobPos;
        std::string appColorName;
        fs=0;
        ts=0;

        pthread_mutex_lock(&memMutex);

        //present=wmv_get<double>(colorName+".present");
        present=wmv_get<double>(colorName+".reached");

        if(present && !armMoving){

            double count;
            count=wmv_get<double>("blob.count");
            for(int i=0;i<count;i++){
                ss<<"blob["<<i<<"]";
                //appColor=wmv_get<double>(ss.str()+".color");
                appColorName=wmv_get<std::string>(ss.str()+".color");
                if(appColorName==colorName){
                    blobPos=wmv_get<double>(ss.str()+".x");
                    distance=wmv_get<double>(ss.str()+".range");
                }
                ss.str("");
            }

            //calcola il centro della finestra
            double center=wmv_get<double>("blob.width");
            center=center/2;
            //std::cout<<colorName<<": "<<distance<<"\n";
            if(distance>ATHAND)
                fs=0.1;

            //e ruota finchè non si trova al centro dell'oggetto
            if(blobPos<center-20) ts=20;
            else if(blobPos>center+20)
                ts=-20;
            else if(blobPos<center-10)
                ts=10;
            else if(blobPos>center+10)
                ts=-10;
            rel=true;
        }
        else if(armMoving && armControl){
            fs=0;
            ts=0;
            rel=true;
            //std::cout<<colorName<<" arm moving\n";
            //questa WMV è un grandissimo pezzotto xD -> serve per bloccare color.reached a true anche
            //se il colore non è più visibile, mentre il braccio lo prende
            wmv_set<std::string>("blob.moving",colorName);
            distance=ATHAND;
        }
        else if(avoidanceDisabled){
//            std::cout<<"avoidance enabled! (color not present)\n";
            //attacca l'avoidance
            std::cout<<this->getInstance()<<" avoid enabled ps\n";
            std::cout<<"present: "<<present<<" armMov: "<<armMoving<<" armCtrl: "<<armControl<<"\n";
            wmv_set<double>("avoid.disabled",0);
            avoidanceDisabled=false;
        }

        pthread_mutex_unlock(&memMutex);

        return rel;
    }
    void motorSchema(){
        //la posizione 8,8 si trova al di fuori della scena ed è considerata lo zaino
        double x=8,y=8,a;
        double appCount;

        std_msgs::String vrep_target;

        pthread_mutex_lock(&memMutex);

        //presta la massima attenzione
        updateRtm(distance,BLOBREACHED_PLACE,CLOSE);

        //std::cout<<"place: "<<fs<<","<<ts<<"\n";

        double sendResult=wmv_compete("engineStream","engine.fs",fs);
        wmv_compete("engineStream","engine.ts",ts);

        std::vector<WM_node *> sortedwm = sortNodes(WM->tree2list());
        for(int i=0; i < sortedwm.size(); i++)
            if(sortedwm[i]->instance == "alive")
                sortedwm.erase(sortedwm.begin()+i);


//        std::cout<<"PROCESS: "<<avoidanceDisabled<<" "<<sortedwm[0]->instance<<"-"<<sortedwm[0]->rtm
//                <<" "<<sortedwm[1]->instance<<"-"<<sortedwm[1]->rtm<<"\n";

        //se l'avoidance non è già stata disabilitata e
        if ( !avoidanceDisabled &&
                //o io sono il processo più enfatizzato
                ( sortedwm[0]->instance == this->getInstance() ||
                //oppure l'avoidance è il processo più enfatizzato ed io sono esattamente il secondo
                ( sortedwm[0]->instance == "avoid" && sortedwm[1]->instance == this->getInstance() ) ) ) {
        //if ( ( sendResult != 0 ) && !avoidanceDisabled ) {
//            std::cout<<"avoidance disabled! (win variable "<<sendResult<<" ) \n";
//            std::cout<<"        old: "<< WM->getNodesByInstance("engineStream")[0]->oldWinner << " "<< WM->getNodesByInstance(WM->getNodesByInstance("engineStream")[0]->oldWinner)[0]->rtm <<"\n";

            //stacca l'avoidance
            std::cout<<this->getInstance()<<"avoid DISABLED\n";
            wmv_set<double>("avoid.disabled", 1);
            avoidanceDisabled=true;
        }
        else if(sendResult==0 && avoidanceDisabled){
            std::cout<<"avoidance enabled! (loose variable -> "<< wmv_get<std::string>("engine.fs.winner") <<" wins )\n";
            //attacca l'avoidance
            std::cout<<this->getInstance()<<"avoid enabled ms\n";
            wmv_set<double>("avoid.disabled", 0);
            avoidanceDisabled=false;
        }

        if(sendResult!=0 && fs==0 && ts==0){
            //std::cout<<"exec\n";
            if(!armMoving){
                std::cout<<this->getInstance()<<"start moving\n";
                //se devo rilasciare l'oggetto (ie. non devo prenderlo)
                if (instance2vector(getInstance())[3] != "knapsack") {
                    //vrep_target.data = instance2vector(getInstance())[3];
                    vrep_target.data = "place " + instance2vector(getInstance())[1];
                }
                //altrimenti devo meterlo nello zaino
                else{
                    vrep_target.data = "pick " + instance2vector(getInstance())[1];
                }

                pb.publish(vrep_target);
                armMoving = true;
                //sono io che sto controllando il braccio
                armControl = true;
            }
            else if(armGoal){
                std::cout<<this->getInstance()<<"stop moving\n";
                //se devo rilasciare l'oggetto (ie. non devo prenderlo)
                if (instance2vector(getInstance())[3] != "knapsack") {

                    if (instance2vector(getInstance())[3] != "ground") {

                        //setta locazione.oggetto a TRUE (l'oggetto è in locazione)
                        wmv_set<double>(instance2vector(getInstance())[3] + "." + instance2vector(getInstance())[1], 1);
                        //assumo lo abbia anche l'utente
                        wmv_set<double>("worker." + instance2vector(getInstance())[1], 1);

                    }

                    wmv_set<double>("knapsack.full", 0);
                    appCount = wmv_get<double>("knapsack.count");
                    appCount--;
                    wmv_set<double>("knapsack.count", appCount);

                    //l'oggetto non è più nel mio zaino
                    wmv_set<double>("knapsack." + instance2vector(getInstance())[1], 0);
                }                    //altrimenti mettilo nello "zaino"
                else {
                    appCount = wmv_get<double>("knapsack.count");
                    appCount++;
                    wmv_set<double>("knapsack.count", appCount);

                    if (appCount == 3)
                        wmv_set<double>("knapsack.full", 1);
                    else
                        wmv_set<double>("knapsack.full", 0);

                    //std::cout<<"place: "<<"knapsack."+instance2vector(getInstance())[1]<<"\n";
                    wmv_set<double>("knapsack." + instance2vector(getInstance())[1], 1);

                    //moveObjectRandomly(instance2vector(getInstance())[1]);
                }
                wmv_set<double>(getInstance() + ".done", 1);

                if(wmv_get<double>("knapsack.count")!=0)
                    wmv_set<double>("knapsack.void", 0);
                else
                    wmv_set<double>("knapsack.void", 1);

                std::cout << this->getInstance() << ": ...done " << appCount << "\n";

                wmv_set<std::string>("blob.moving","null");

                if (avoidanceDisabled) {
                    //                std::cout<<"avoidance enabled! (goal reached)\n";
                    //attacca l'avoidance
                    std::cout<<this->getInstance()<<"avoid enabled ms2\n";
                    wmv_set<double>("avoid.disabled", 0);
                    avoidanceDisabled = false;
                }
                std::cout<<this->getInstance()<<"stopped\n";
                armGoal=false;
                armMoving=false;
                //non ho più il controllo del braccio
                armControl=false;
            }
        }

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
        wmv_set<double>(getInstance()+".done",0);

        if(avoidanceDisabled){
            //attacca l'avoidance
            wmv_set<double>("avoid.disabled", 0);
            avoidanceDisabled=false;
        }

        pthread_mutex_unlock(&memMutex);
    }
//    void moveObjectRandomly(std::string target) {
//
//        int choice=0;
//
//        for(int i=0; i < air_objects.size(); i++) {
//            if(air_objects[i]==target){
//                air_objects.erase(air_objects.begin() + i);
//                i--;
//            }
//        }
//
//        for(int i=0; i < air_objects.size(); i++) {
//            if (target != air_objects[i]) {
//                srand(time(NULL) + randomCount++);
//                choice = iRand(1, 3) - 1;
//
//                char* object = new char(air_objects[i].length());
//                strcpy(object,air_objects[i].c_str());
//
//                if (choice == 0)
//                    world.SetPose2d(object,6,5+i,dtor(0));
//                else if (choice == 1)
//                    world.SetPose2d(object,0,5+i,dtor(0));
//                else if (choice == 2)
//                    world.SetPose2d(object,-7,3+i,dtor(0));
//            }
//            std::cout<<air_objects[i]<<" moved to "<<choice<<"\n";
//        }
//
//        srand(time(NULL) + randomCount++);
//        choice = iRand(1, 2) - 1;
//        if (choice == 0)
//            world.SetPose2d("worker", 0, 2, dtor(0));
//        else if (choice == 1)
//            world.SetPose2d("worker", 8, 8, dtor(0));
//
//        std::cout<<"worker moved to "<<choice<<"\n";
//    }
//    //genera un intero casuale tra iMin e iMax
//    int iRand(int iMin, int iMax) {
//        randomCount++;
//        srand(time(NULL) + randomCount);
//        return (rand() % iMax + iMin);
//    }
private:
       double color;
       std::string colorName;
       double fs;
       double ts;
       double distance;
       bool avoidanceDisabled;
       ros::NodeHandle nh;
       ros::Publisher pb;
       ros::Subscriber sb;
       bool armControl;
       int randomCount;
};

#endif	/* VREP_PLACE_H */

