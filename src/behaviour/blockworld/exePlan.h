/* 
 * File:   exePlan.h
 * Author: hargalaten
 *
 * Created on 19 febbraio 2015, 15.00
 */

#ifndef EXEPLAN_H
#define	EXEPLAN_H

#include "../../seed_header.h"

//#define PLANBONUS 0 //bonus nullo
#define PLANBONUS 6 //bonus standard
//#define PLANBONUS 100 //bonus alto

class Landmark{
public:
    Landmark(std::string inName,int inX,int inY){
        name=inName;
        x=inX;
        y=inY;
    }
    std::string name;
    int x,y;
};

class RandSetPlayerBehaviour : public Behaviour{
public:
    RandSetPlayerBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
    }
    bool perceptualSchema(){
        
        return true;
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        
        if(dead())
            return;
        
        //moveObjectRandomly( std::string("none") );
        
        remove(WM->getNodesByInstance(this->getInstance())[0]);
        
        pthread_mutex_unlock(&memMutex);
    }
    void start(){
        pthread_mutex_lock(&memMutex);
        
        pthread_mutex_unlock(&memMutex);
    
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".done",0);
        
        pthread_mutex_unlock(&memMutex);
    }
    /*
    void moveObjectRandomly(std::string target) {
        int choice=0;
        
        for(int i=0; i < air_objects.size(); i++) {
            if(air_objects[i]==target){
                air_objects.erase(air_objects.begin() + i);
                i--;
            }
        }
        
        for(int i=0; i < air_objects.size(); i++) {
            if (target != air_objects[i]) {
                srand(time(NULL) + randomCount++);
                choice = iRand(1, 3) - 1;
                
                char* object = new char(air_objects[i].length());
                strcpy(object,air_objects[i].c_str());
                
//                if (choice == 0)
//                    world.SetPose2d(object,6,5+i,dtor(0));
//                else if (choice == 1)
//                    world.SetPose2d(object,0,5+i,dtor(0));
//                else if (choice == 2)
//                    world.SetPose2d(object,-7,3+i,dtor(0));
            }    
            std::cout<<air_objects[i]<<" moved to "<<choice<<"\n";
        }
        
        srand(time(NULL) + randomCount++);
        choice = iRand(1, 2) - 1;
//        if (choice == 0)
//            world.SetPose2d("worker", 0, 2, dtor(0));
//        else if (choice == 1)
//            world.SetPose2d("worker", 8, 8, dtor(0));
        
        std::cout<<"worker moved to "<<choice<<"\n";
    }
    */
    //genera un intero casuale tra iMin e iMax
    int iRand(int iMin, int iMax) {
        randomCount++;
        srand(time(NULL) + randomCount);
        return (rand() % iMax + iMin);
    }
private:
    int i;
    int randomCount;
    std::vector < class Landmark > landmark;
};

class SetPlayerBehaviour : public Behaviour{
public:
    SetPlayerBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        landmark.push_back(Landmark("red", -6, -6));
        landmark.push_back(Landmark("green", 6, -3));
        landmark.push_back(Landmark("yellow", -7, 5));
        landmark.push_back(Landmark("worker", 6, 6));
        landmark.push_back(Landmark("north", 0, 7));
        landmark.push_back(Landmark("center", -1, 1));
        landmark.push_back(Landmark("west", -7, -2));
        landmark.push_back(Landmark("south", 2, -5));
        
    }
    bool perceptualSchema(){
        
        return true;
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        
        if(dead())
            return;
        
        remove(WM->getNodesByInstance(this->getInstance())[0]);
        
        pthread_mutex_unlock(&memMutex);
    }
    void start(){
        pthread_mutex_lock(&memMutex);
        
//        world.SetPose2d("planMarker",1,1,dtor(0));
        
        //set random positions
//        setObjPos("objOrange");
//        setObjPos("objYellow");
//        setObjPos("objRed");
//        setObjPos("objGreen");
//        setObjPos("worker");
        
        //test1
//        setObjPos("objOrange",0);
//        setObjPos("objYellow",4);
//        setObjPos("objRed",6);
//        setObjPos("objGreen",5);
//        setObjPos("worker",7);
        
        //test2
//        setObjPos("objOrange",0);
//        setObjPos("objYellow",5);
//        setObjPos("objRed",6);
//        setObjPos("objGreen",4);
//        setObjPos("worker",1);
        
        //test3
//        setObjPos("objOrange",6);
//        setObjPos("objYellow",5);
//        setObjPos("objRed",2);
//        setObjPos("objGreen",0);
//        setObjPos("worker",1);
        
        //************************ TEST 2.0 ************************
        
        //test1
//        setObjPos("objOrange",7);
//        setObjPos("objYellow",4);
//        setObjPos("objRed",0);
//        setObjPos("objGreen",5);
//        setObjPos("worker",2);
        
        //test2
        setObjPos("objOrange",5);
        setObjPos("objYellow",4);
        setObjPos("objRed",2);
        setObjPos("objGreen",0);
        setObjPos("objPink",6);
        setObjPos("objBrown",7);
        setObjPos("worker",1);
        
        pthread_mutex_unlock(&memMutex);
    
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(getInstance()+".done",0);
        
        //attacca l'avoidance
        //wmv_set<double>("avoid.disabled",0);
        
        pthread_mutex_unlock(&memMutex);
    }
    void setObjPos(char * obj){
        std::string sObj(obj);
        i=iRand(0,landmark.size());
//        world.SetPose2d(obj,landmark[i].x,landmark[i].y,dtor(0));
        std::cout<<"position: "<<sObj<<"->"<<landmark[i].name<<"\n";
        std::stringstream ss;
        ss<<"assert(position(" << sObj << "," << landmark[i].name << "))";
        ec_post_string(ss.str().c_str());
        EC_resume();
    }
    void setObjPos(char * obj, int li){
        std::string sObj(obj);
//        world.SetPose2d(obj,landmark[li].x,landmark[li].y,dtor(0));
        std::cout<<"position: "<<sObj<<"->"<<landmark[li].name<<"\n";
        std::stringstream ss;
        ss<<"assert(position(" << sObj << "," << landmark[li].name << "))";
        ec_post_string(ss.str().c_str());
        EC_resume();
    }
    //genera un intero casuale tra iMin e iMax
    int iRand(int iMin, int iMax) {
        randomCount++;
        srand(time(NULL) + randomCount);
        return (rand() % iMax + iMin);
    }
private:
    int i;
    int randomCount;
    std::vector < class Landmark > landmark;
};

//BW
class exeSeqBehaviour : public BWBehaviour{
public:   
    exeSeqBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        waitTime=PLANWAITTIME;
        repair=false;
        
    }
    void start(){
        std::string clear=this->getInstance();
        
        step=0;
        
        std::vector< std::string > oldGoalList;
        
        EC_ref goalFromEclipse;
        EC_word goal,goalList;
        
        EC_ref constraintFromEclipse;
        EC_word constraint,constraintList;
        
        //pulisci l'istanza dai caratteri di inizio e fine lista
        clear.erase(std::remove(clear.begin(), clear.end(), '['), clear.end());
        clear.erase(std::remove(clear.begin(), clear.end(), ']'), clear.end());
        
        //prendo la mia istanza
        myAddress = WM->getNodesByInstance(this->getInstance())[0];
        
        //per ogni schema del piano
        for(int i=1; i<instance2vector(clear).size(); i++){
            //aggiungilo alla WM come figlio del piano
            WM_node *new_son = new WM_node(instance2vector(clear)[i],myAddress);
            
            
            //controlla se ha dei vincoli
            std::string constraintString="getConstraint("+(instance2vector(clear)[i])+")";
            post_goal(constraintString.c_str());
            EC_resume();
            
            //se esiste un vincolo per lo schema
            if (EC_resume(EC_atom("ok"), constraintFromEclipse) == EC_yield) {
                constraintList = EC_word(constraintFromEclipse);
                //estrai i vari elementi del vincolo
                while (constraintList.is_nil()) {
                    constraintList.is_list(constraint, constraintList);
                    //std::cout << "constraint: " << functor2string(constraint) << "\n";

                    //aggiungi gli elementi del vincolo al releaser
                    new_son->releaser.push_back(functor2string(constraint));
                }
            }

            //congeda ECLIPSE
            EC_resume();
            
            actionList.push_back(new_son);
            
        }
        
        myAddress->son.push_back(actionList[step]);
    }
    bool perceptualSchema(){
        //se non succede nulla attiva il motor schema (repair-replan)
        bool release=true;
        int i=0;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.2);
        //se ho un figlio
        if(myAddress->son.size()!=0){
            //se ha raggiunto il goal
            if (myAddress->son[0]->goalStatus()) {
                std::cout << "exePlan: " << myAddress->son[i]->instance << " done!\n";
                //rimuovilo dalla WM
                remove(myAddress->son[0]);
                        
                //passa al prossimo step
                step++;
                
                //se ho ancora azioni da svolgere
                if(step<actionList.size()){
                    //inserisci la prossima azione
                    myAddress->son.push_back(actionList[step]);
                }
                    
                //non cambiare nulla
                release=false;
                
            }
            //se è rilasciato  
            else if ( myAddress->son[0]->releaserStatus() ) {
                    //continua col piano corrente
                    release = false;
                    //resetta il tempo d'attesa
                    waitTime = PLANWAITTIME;
                    
            }
            //altrimenti (il primo figlio non è rilasciato e non ha raggiunto il goal)    

            //se devo attivare lo schema motorio, ma il tempo d'attesa non è scaduto
            if (release && waitTime > 0) {
                //allora decrementa il tempo d'attesa
                waitTime -= this->getRtm();
                //non attivare ancora lo schema motorio
                release = false;
            }
        }
        
        pthread_mutex_unlock(&memMutex);
        return release;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        
        //resetta il tempo d'attesa (potrebbe essere riutilizzato dopo)
        waitTime=PLANWAITTIME;
        
        //se ho finito i figli
        if(myAddress->son.size()==0){
            //mi rimuovo dalla WM
            remove(myAddress);
            //piano completo
            std::cout<<"exePlan: ACCOMPLISHED!\n";
        }
        //se non ho ancora tentato il repair
        else if(!repair){
            int breakPoint=myAddress->son.size();
            std::stringstream toSat;
            
            std::cout<<"exePlan: REPAIR "<<myAddress->son[0]->instance
                    <<", "<<myAddress->son[0]->amplification<<"\n";
            
            //prova ad attivarlo
            toSat.str("");
            toSat << "sat(" << getReleaserList(myAddress->son[0]) << ")";
            WM_node *newSon=new WM_node(toSat.str(),myAddress);
            newSon->amplification=myAddress->son[0]->amplification+1;
            myAddress->son.insert(myAddress->son.begin(),newSon);
            std::cout << "exePlan: " << toSat.str() << "\n";
            
//            //per ogni elemento del piano
//            for(int i=0; i<breakPoint; i++){
//            //se non ha ragiunto il goal
//            if(!myAddress->son[i]->goalStatus() ){
//                //prova ad attivarlo
//                toSat.str("");
//                toSat<<"sat("<<getReleaserList(myAddress->son[i])<<")";
//                myAddress->addSon(toSat.str());
//                std::cout<<"bwPlan (BlockWorld): "<<toSat.str()<<"\n";
//                }
//            }
            //ho provato a riparare il piano
            repair=true;
        }
        else{
            std::cout << "exePlan: NEED REPLAN!\n";
            if (dead()) return;
            printWM(WM);
            remove(myAddress);
        }
        
        pthread_mutex_unlock(&memMutex);
    }
    std::string getReleaserList(WM_node* target){
        
        //prendi la lista delle variabili da soddisfare
        std::stringstream releaserString;
        bool firstVar = true;

        //apri sat con la PROLOG-list
        releaserString << "[";

        //per ogni elemento del releaser
        for (int i = 0; i < target->releaser.size(); i++) {
            //se è la prima inserita
            if (firstVar) {
                //aggiungila alla PROLOG-list direttamente
                releaserString << target->releaser[i];
                //non sono più la prima
                firstVar = false;
            } else
                //altrimenti aggiungi anche la virgola
                releaserString << "," << target->releaser[i];
        }

        //chiudi sat e la PROLOG-list
        releaserString << "]";
        
        return releaserString.str();
    }
    /*
     * questa funzione inserisce il nuovo goal (newGoal) nella lista dei vecchi goal (oldGoal)
     * mantenendo la corenza:
     *      se c'è una contraddizione tra nuovo e vecchio goal, la lista che ne risulta dovrà contenere
     *      il valore più aggiornato (ie. quello del nuovo goal).
     */
    std::vector< std::string > constraintInsert(std::vector< std::string > oldGoal, std::string newGoal){
        bool changed;
        int j;
        std::string toFind;
        changed = false;
        j = 0;
        toFind = "";
        //se l'elemento è negato
        if (newGoal[0] == '-') {
            //devi cercare la variabile non negata
            toFind = newGoal.substr(1, newGoal.size() - 1);
        }            
        //altrimenti
        else {
            //devi cercare la variabile negata
            toFind = "-";
            toFind.append(newGoal, 0, newGoal.size());
        }
        //mentre non ho sostituito e la lista dei vecchi goal non è finita
        while (!changed && j < oldGoal.size()) {
            //se l'elemento attuale della lista è la variabile che cerco
            //      (ie. è l'opposto del'attuale elemento del nuovo goal)
            if (oldGoal[j] == toFind) {
                //allora la sostituisco con quella del nuovo goal
                oldGoal[j] = newGoal;
                changed = true;
            }
            j++;
        }
        //se non ho sostituito nulla nel ciclo precedente
        if (!changed){
            //allora non c'è contraddizione, quindi aggiungo la nuova variabile
            oldGoal.push_back(newGoal);
        }
        
        return oldGoal;
    }
protected:
    std::string toPick;
    WM_node* myAddress;
    bool repair;
    double step;
    double waitTime;
    std::vector< WM_node* > actionList;
};

//BW
class exePlanBehaviour : public BWBehaviour{
public:   
    exePlanBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        waitTime=PLANWAITTIME;
        repair=false;
        
    }
    void start(){
        std::string clear=this->getInstance();
        //std::cout<<"piano: "<<clear<<"\n";
        std::vector< std::string > oldGoalList;
        
        EC_ref goalFromEclipse;
        EC_word goal,goalList;
        
        EC_ref constraintFromEclipse;
        EC_word constraint,constraintList;
        
        //pulisci l'istanza dai caratteri di inizio e fine lista
        clear.erase(std::remove(clear.begin(), clear.end(), '['), clear.end());
        clear.erase(std::remove(clear.begin(), clear.end(), ']'), clear.end());
        
        //prendo la mia istanza
        myAddress = WM->getNodesByInstance(this->getInstance())[0];
        
        //per ogni schema del piano
        for(int i=1; i<instance2vector(clear).size(); i++){
            //aggiungilo alla WM come figlio del piano
            WM_node* new_son = myAddress->addSon(instance2vector(clear)[i]);
            
            //controlla se ha dei vincoli
            std::string constraintString="getConstraint("+(instance2vector(clear)[i])+")";
            post_goal(constraintString.c_str());
            EC_resume();
            
            //se esiste un vincolo per lo schema
            if (EC_resume(EC_atom("ok"), constraintFromEclipse) == EC_yield) {
                constraintList = EC_word(constraintFromEclipse);
                //estrai i vari elementi del vincolo
                while (constraintList.is_nil()) {
                    constraintList.is_list(constraint, constraintList);
                    //std::cout << "constraint: " << functor2string(constraint) << "\n";

                    //aggiungi gli elementi del vincolo al releaser
                    new_son->releaser.push_back(functor2string(constraint));
                }
            }

            //congeda ECLIPSE
            EC_resume();
            
            //begin{propagazione vincoli}
            
            //se ho dei vincoli aggiuntivi (ie. goal degli schemi precedenti)
            if(oldGoalList.size()!=0){
                for(int k=0;k<oldGoalList.size();k++){
                    //aggiungi gli elementi del goal precedente al releaser
                    new_son->releaser.push_back(oldGoalList[k]);
                }
            }
                
            //richiedi ad ECLIPSE le conseguenze (NB le variabili dicono goal ma sono effetti)
            std::string goalString = "getEffect(" + (instance2vector(clear)[i]) + ")";
            post_goal(goalString.c_str());
            EC_resume();


            //se esiste un goal per lo schema
            if (EC_resume(EC_atom("ok"), goalFromEclipse) == EC_yield) {
                goalList = EC_word(goalFromEclipse);
                //estrai i vari elementi del goal
                while (goalList.is_nil()) {
                    goalList.is_list(goal, goalList);
                    //std::cout<<"goal: "<<functor2string(goal)<<"\n";

                    //aggiungi l'elemento del goal alla lista dei vincoli aggiuntivi
                    oldGoalList=constraintInsert(oldGoalList,functor2string(goal));
                    //oldGoalList.push_back(functor2string(goal));
                    
                }
//                for(int q=0;q<oldGoalList.size();q++)
//                        std::cout<<oldGoalList[q]<<"\n";
//                std::cout<<"\n";
            }

            //congeda ECLIPSE
            EC_resume();
            
            //end{propagazione vincoli}

            //premia l'i-esimo elemento del piano (premio compreso tra [0..n])
            //new_son->amplification+=i-1;
            //std::cout<<"apm: "<<new_son->amplification<<"\n";
            
            //premia l'i-esimo elemento del piano (premio decrescente)
            //new_son->amplification+=2*( instance2vector(clear).size() - i);
            //new_son->amplification+=( instance2vector(clear).size() - 1 ) - i;
            
        }
        
        myAddress->son[0]->amplification+=PLANBONUS;
    }
    bool perceptualSchema(){
        //se non succede nulla attiva il motor schema (repair-replan)
        event=true;
        int i=0;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.2);
        //se ho dei figli
        if(myAddress->son.size()!=0){
            //mentre ho ancora figli da controllare
            
            while (i < myAddress->son.size()) {

                //se il primo figlio ha raggiunto il goal
                if (myAddress->son[0]->goalStatus()) {
                    std::cout << "exePlan: " << myAddress->son[i]->instance << " done!\n";
                    //rimuovilo dalla WM
                    remove(myAddress->son[i]);
                    //non cambiare nulla
                    event = false;
                    
                    //non usare la guida teleologica
                    myAddress->amplify(-1);
                    
                    if(i==0 && myAddress->son.size()!=0){
                        myAddress->son[0]->amplify(PLANBONUS);
                        std::cout<<"exePlan: "<<myAddress->son[0]->instance<<" get BONUS\n";
                    }
                    
                    i--;

                }                    //se è rilasciato  
                else if (myAddress->son[i]->releaserStatus()) {
                    //continua col piano corrente
                    event = false;
                    //resetta il tempo d'attesa
                    waitTime = PLANWAITTIME;

                    //sblocca il piano (potrebbe essere stato bloccato in precedenza)
                    for (int i = 0; i < myAddress->son.size(); i++) {
                        myAddress->son[i]->freezed = false;
                    }
                }                    //altrimenti (il primo figlio non è rilasciato e non ha raggiunto il goal)
                else {
                    //blocca momentaneamente tutto il piano
                    for (int j = 0; j < myAddress->son.size(); j++) {
                        myAddress->son[j]->freezed = true;
                    }
                }
                i++;
            }

            //se devo attivare lo schema motorio, ma il tempo d'attesa non è scaduto
            if (event && waitTime > 0) {
                //allora decrementa il tempo d'attesa
                waitTime -= this->getRtm();
                //non attivare ancora lo schema motorio
                event = false;
            }
        }
        
        pthread_mutex_unlock(&memMutex);
        return true;
    }
    void motorSchema(){
        if ( event) {
            pthread_mutex_lock(&memMutex);

            //resetta il tempo d'attesa (potrebbe essere riutilizzato dopo)
            waitTime = PLANWAITTIME;

            //se ho finito i figli
            if (myAddress->son.size() == 0) {
                //mi rimuovo dalla WM
                remove(myAddress);
                //piano completo
                std::cout << "exePlan: ACCOMPLISHED!\n";
            }                //se non ho ancora tentato il repair
            else if (!repair) {
                int breakPoint = myAddress->son.size();
                std::stringstream toSat;

                std::cout << "exePlan: REPAIR " << myAddress->son[0]->instance
                        << ", " << myAddress->son[0]->amplification << "\n";

                //prova ad attivarlo
                toSat.str("");
                toSat << "sat(" << getReleaserList(myAddress->son[0]) << ")";
                WM_node *newSon = new WM_node(toSat.str(), myAddress);
                newSon->amplification = myAddress->son[0]->amplification + 1;
                myAddress->son.insert(myAddress->son.begin(), newSon);
                std::cout << "exePlan: " << toSat.str() << "\n";

                //            //per ogni elemento del piano
                //            for(int i=0; i<breakPoint; i++){
                //            //se non ha ragiunto il goal
                //            if(!myAddress->son[i]->goalStatus() ){
                //                //prova ad attivarlo
                //                toSat.str("");
                //                toSat<<"sat("<<getReleaserList(myAddress->son[i])<<")";
                //                myAddress->addSon(toSat.str());
                //                std::cout<<"bwPlan (BlockWorld): "<<toSat.str()<<"\n";
                //                }
                //            }
                //ho provato a riparare il piano
                repair = true;
            } else {
                std::cout << "exePlan: NEED REPLAN!\n";
                if (dead()) return;
                printWM(WM);
                remove(myAddress);
            }

            pthread_mutex_unlock(&memMutex);
        }
    }
    std::string getReleaserList(WM_node* target){
        
        //prendi la lista delle variabili da soddisfare
        std::stringstream releaserString;
        bool firstVar = true;

        //apri sat con la PROLOG-list
        releaserString << "[";

        //per ogni elemento del releaser
        for (int i = 0; i < target->releaser.size(); i++) {
            //se è la prima inserita
            if (firstVar) {
                //aggiungila alla PROLOG-list direttamente
                releaserString << target->releaser[i];
                //non sono più la prima
                firstVar = false;
            } else
                //altrimenti aggiungi anche la virgola
                releaserString << "," << target->releaser[i];
        }

        //chiudi sat e la PROLOG-list
        releaserString << "]";
        
        return releaserString.str();
    }
    /*
     * questa funzione inserisce il nuovo goal (newGoal) nella lista dei vecchi goal (oldGoal)
     * mantenendo la corenza:
     *      se c'è una contraddizione tra nuovo e vecchio goal, la lista che ne risulta dovrà contenere
     *      il valore più aggiornato (ie. quello del nuovo goal).
     */
    std::vector< std::string > constraintInsert(std::vector< std::string > oldGoal, std::string newGoal){
        bool changed;
        int j;
        std::string toFind;
        changed = false;
        j = 0;
        toFind = "";
        //se l'elemento è negato
        if (newGoal[0] == '-') {
            //devi cercare la variabile non negata
            toFind = newGoal.substr(1, newGoal.size() - 1);
        }            
        //altrimenti
        else {
            //devi cercare la variabile negata
            toFind = "-";
            toFind.append(newGoal, 0, newGoal.size());
        }
        //mentre non ho sostituito e la lista dei vecchi goal non è finita
        while (!changed && j < oldGoal.size()) {
            //se l'elemento attuale della lista è la variabile che cerco
            //      (ie. è l'opposto del'attuale elemento del nuovo goal)
            if (oldGoal[j] == toFind) {
                //allora la sostituisco con quella del nuovo goal
                oldGoal[j] = newGoal;
                changed = true;
            }
            j++;
        }
        //se non ho sostituito nulla nel ciclo precedente
        if (!changed){
            //allora non c'è contraddizione, quindi aggiungo la nuova variabile
            oldGoal.push_back(newGoal);
        }
        
        return oldGoal;
    }
protected:
    std::string toPick;
    WM_node* myAddress;
    bool repair;
    double waitTime;
    bool event;
};


#endif	/* EXEPLAN_H */

