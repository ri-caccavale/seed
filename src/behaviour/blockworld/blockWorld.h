/* 
 * File:   blockWorld.h
 * Author: hargalaten
 *
 * Created on 3 novembre 2014, 12.16
 */

#ifndef BLOCKWORLD_H
#define	BLOCKWORLD_H

#include "../../seed_header.h"

#define CHANGEWORLD 2

#define PLANWAITTIME 1

class block{
public:
    block(){
        name="empty";
        color="none";
    }
    std::string name;
    std::string color;
};

typedef std::vector< std::vector<block> > bw_state;

class BWBehaviour : public Behaviour{
public:
    void exit(){
        //std::cout<<"SYSTEM (blockWorld): "<<getInstance()<<" off!\n";
    }
    void start(){
        //std::cout<<"SYSTEM (blockWorld): "<<getInstance()<<" on!\n";
    };
    //genera un intero casuale tra iMin e iMax
    int iRand(int iMin, int iMax) {
        randomCount++;
        srand(time(NULL) + randomCount);
        return (rand() % iMax + iMin);
    }
    //stampa lo stato del mondo
    void bw_print( bw_state state){
        for(int i=0;i<state.size(); i++){
            std::cout<<"[ ";
            for(int j=0; j<state[i].size(); j++){
                std::cout<<state[i][j].name<<" ";
            }
            std::cout<<"] ";
        }
        std::cout<<"\n";
    }
    bool randomChange(){
        //cambio lo stato del mondo con probabilità 1/CHANGEWORLD
        if(randomize && iRand(0,CHANGEWORLD)==0){
            pthread_mutex_lock(&memMutex);
            //genero il nuovo stato casuale
            bw_state newState=randomState();
            //aggiorno la WM
            wmv_set< bw_state >("bwStream.state",newState);
            //questo è solo per eventuali stampe
            worldState=newState;
            //stampo lo stato
            std::cout<<"random change! (blockWorld): \n";
            pthread_mutex_unlock(&memMutex);
            //ho cambiato lo stato
            return true;
        }
        //non ho cambiato lo stato
        return false;
//        else
//            std::cout<<"..no change (blockWorld) \n";
    }
    bw_state randomState(){
        std::vector<block> blockList=wmv_get< std::vector<block> >("bwStream.blockList");
        bw_state newState;
        std::vector<block> support;
        newState.push_back( support );
        
        //first identifica il primo blocco di una pila
        bool first=true;
        int i=0;
        
        //finche non ho assegnato tutti i blocchi
        while(blockList.size()>0){
            int p_pile=1;
            //se non è il primo blocco della pila
            if(!first)
                //allora ho il 50% di prob. di restare sulla pila
                p_pile=iRand(1,10);
            else
                //altrimenti resto sulla pila ma ho assegnato un blocco
                first=false;
            
            //std::cout<<"p:pile: "<<p_pile<<"\n";
            
            //se devo restare sulla pila
            if(p_pile<=5){
                //scelgo a caso un blocco non assegnato
                int p_block=iRand(0,blockList.size());
                //lo inserisco sulla pila
                newState[i].push_back(blockList[p_block]);
                //cancello il blocco tra gli assegnati
                //blockList[p_block].delete();
                blockList.erase(blockList.begin() + p_block);
            }
            else{
                //altrimenti cambio pila
                first=true;
                std::vector<block> support;
                newState.push_back( support );
                i++;
            }
        }
        randomize=false;
        return newState;
    }
protected:
    bw_state worldState;
    int randomCount;
    bool randomize;
};

// ****************************************************************

class bwStreamBehaviour : public BWBehaviour{
public:   
    bwStreamBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        //stato iniziale del mondo (Sussman's anomaly)
        block a,b,c;
        a.name="a";
        b.name="b";
        c.name="c";
        std::vector< block > pile1,pile2,list;
        pile1.push_back(a);
        pile1.push_back(c);
        pile2.push_back(b);
        worldState.push_back(pile1);
        worldState.push_back(pile2);
        wmv_set< bw_state >("bwStream.state",worldState);
        list.push_back(a);
        list.push_back(b);
        list.push_back(c);
        wmv_set< std::vector< block > >("bwStream.blockList",list);
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.1);
        worldState=wmv_get< bw_state >("bwStream.state");
        
        //resetta (a false) tutte le variabili modificate in precedenza
        for(int i=0; i<oldVar.size(); i++){
            wmv_set< double >(oldVar[i],0);
        }
        oldVar.clear();
        
        //aggiorna le variabili in base allo stato del mondo
        std::stringstream ss;
        //per ogni blocco
        for(int i=0; i<worldState.size(); i++){
            for(int j=0; j<worldState[i].size(); j++){
                
                //se il blocco è il primo della pila
                if(j == 0){
                    //allora è a terra
                    ss<<worldState[i][j].name<<".on.gnd";
                    oldVar.push_back(ss.str());
                    wmv_set< double >(ss.str(),1);
                    ss.str("");
                }
                
                //se il blocco è l'ultimo della pila
                if(j == (worldState[i].size()-1)){
                    //allora è libero
                    ss<<worldState[i][j].name<<".free";
                }
                //altrimenti
                else{
                    //allora è sotto un altro blocco
                    ss<<worldState[i][j+1].name<<".on."<<worldState[i][j].name;
                }
                //aggiorna la variabile
                oldVar.push_back(ss.str());
                wmv_set< double >(ss.str(),1);
                ss.str("");
            }
        }
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::vector< std::string > oldVar;
};


class bwPlanBehaviour : public BWBehaviour{
public:   
    bwPlanBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        waitTime=PLANWAITTIME;
        repair=false;
        
    }
    void start(){
        std::string clear=this->getInstance();
        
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
            new_son->amplification+=( instance2vector(clear).size()  ) - i;
            //new_son->amplification+=( instance2vector(clear).size() - 1 ) - i;
            
        }
    }
    bool perceptualSchema(){
        //se non succede nulla attiva il motor schema (repair-replan)
        bool release=true;
        int i=0;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.2);
        //se ho dei figli
        if(myAddress->son.size()!=0){
            //mentre ho ancora figli da controllare
            
//            while (i < myAddress->son.size()) {
//                //se questo è il primo figlio  ed ha raggiunto il goal
//                if (i == 0 && myAddress->son[i]->goalStatus()) {
//                    std::cout << "bwPlan (BlockWorld): " << myAddress->son[i]->instance << " done!\n";
//                    //rimuovilo dalla WM
//                    remove(myAddress->son[i]);
//                    //non incrementare!! controlla se anche il prossimo ha raggiunto il goal
//                }                    //altrimenti (non è il primo figlio)
//                else {
//                    //se è rilasciato e non completo, oppure non è ancora espanso
//                    if (myAddress->son[i]->releaserStatus() && !myAddress->son[i]->goalStatus()) {
//                        //continua col piano corrente
//                        release = false;
//                        //resetta il tempo d'attesa
//                        waitTime = PLANWAITTIME;
//                    }
//                    //incrementa
//                    i++;
//                }
            


            //se il primo figlio ha raggiunto il goal
            if (myAddress->son[0]->goalStatus()) {
                std::cout << "bwPlan (BlockWorld): " << myAddress->son[i]->instance << " done!\n";
                //rimuovilo dalla WM
                remove(myAddress->son[0]);
                //non cambiare nulla
                release=false;
                
            }
            //se è rilasciato  
            else if ( myAddress->son[0]->releaserStatus() ) {
                    //continua col piano corrente
                    release = false;
                    //resetta il tempo d'attesa
                    waitTime = PLANWAITTIME;
                    
                    //sblocca il piano (potrebbe essere stato bloccato in precedenza)
                    for(int i=0; i<myAddress->son.size(); i++){
                        myAddress->son[i]->freezed=false;
                    }
            }
            //altrimenti (il primo figlio non è rilasciato e non ha raggiunto il goal)
            else {
                //blocca momentaneamente tutto il piano
                for(int i=0; i<myAddress->son.size(); i++){
                    myAddress->son[i]->freezed=true;
                }
            }
                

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
            std::cout<<"bwPlan (BlockWorld): ACCOMPLISHED!\n";
        }
        //se non ho ancora tentato il repair
        else if(!repair){
            int breakPoint=myAddress->son.size();
            std::stringstream toSat;
            
            std::cout<<"bwPlan (BlockWorld): REPAIR "<<myAddress->son[0]->instance
                    <<", "<<myAddress->son[0]->amplification<<"\n";
            
            //prova ad attivarlo
            toSat.str("");
            toSat << "sat(" << getReleaserList(myAddress->son[0]) << ")";
            WM_node *newSon=new WM_node(toSat.str(),myAddress);
            newSon->amplification=myAddress->son[0]->amplification+1;
            myAddress->son.insert(myAddress->son.begin(),newSon);
            std::cout << "bwPlan (BlockWorld): " << toSat.str() << "\n";
            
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
            std::cout << "bwPlan (BlockWorld): NEED REPLAN!\n";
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
    double waitTime;
};



/** questa è la versione del piano dove ogni azione già eseguita viene rimossa ed
 * i vincoli vengono propagati in avanti in modo da evitare conflitto con gli schemi
 * successivi.
 * 
 * il problema principale di questa versione è che l'eccesso di vincoli costringe
 * quasi sempre a ripianificare rendendo vano il repair.
 * ...questa situazione può far divergere l'esecuzione o, comunque, generare dei
 * comportamenti poco plausibili.
 * 
 * @param instance
 */
class bwPlanBehaviour_old : public BWBehaviour{
public:   
    bwPlanBehaviour_old(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        waitTime=PLANWAITTIME;
        repair=false;
        
    }
    void start(){
        std::string clear=this->getInstance();
        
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

            //premia l'i-esimo elemento del piano (premio compreso tra [0..n])
            new_son->amplification+=i-1;
            //premia l'i-esimo elemento del piano (premio decrescente)
            //new_son->amplification+=( instance2vector(clear).size()  ) - i;
            //std::cout<<"apm: "<<new_son->amplification<<"\n";
            
        }
    }
    bool perceptualSchema(){
        //se non succede nulla attiva il motor schema (repair-replan)
        bool release=true;
        int i=0;
        pthread_mutex_lock(&memMutex);
        //se ho dei figli
        if(myAddress->son.size()!=0){
            //mentre ho ancora figli da controllare
            while (i < myAddress->son.size()) {
                //se questo è il primo figlio  ed ha raggiunto il goal
                if (i == 0 && myAddress->son[i]->goalStatus()) {
                    std::cout << "bwPlan (BlockWorld): " << myAddress->son[i]->instance << " done!\n";
                    //rimuovilo dalla WM
                    remove(myAddress->son[i]);
                    //non incrementare!! controlla se anche il prossimo ha raggiunto il goal
                }                    //altrimenti (non è il primo figlio)
                else {
                    //se è rilasciato e non completo, oppure non è ancora espanso
                    if (myAddress->son[i]->releaserStatus() && !myAddress->son[i]->goalStatus()) {
                        //continua col piano corrente
                        release = false;
                        //resetta il tempo d'attesa
                        waitTime = PLANWAITTIME;
                    }
                    //incrementa
                    i++;
                }
            }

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
            std::cout<<"bwPlan (BlockWorld): ACCOMPLISHED!\n";
        }
        //se non ho ancora tentato il repair
        else if(!repair){
            int breakPoint=myAddress->son.size();
            std::stringstream toSat;
            
            std::cout<<"bwPlan (BlockWorld): REPAIR\n";
            
            //per ogni elemento del piano
            for(int i=0; i<breakPoint; i++){
            //se non ha ragiunto il goal
            if(!myAddress->son[i]->goalStatus() ){
                //prova ad attivarlo
                toSat.str("");
                toSat<<"sat("<<getReleaserList(myAddress->son[i])<<")";
                myAddress->addSon(toSat.str());
                std::cout<<"bwPlan (BlockWorld): "<<toSat.str()<<"\n";
                }
            }
            //ho provato a riparare il piano
            repair=true;
        }
        else{
            std::cout << "bwPlan (BlockWorld): NEED REPLAN!\n";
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
    double waitTime;
};



class bwPickBehaviour : public BWBehaviour{
public:   
    bwPickBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        toPick=instance2vector(instance)[1];
        randomize=true;
    }
    bool perceptualSchema(){
        bool release;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.9);
        if(wmv_get< std::string >("bwArm.hand") == "null" )
            release=true;
        else
            release=false;
        pthread_mutex_unlock(&memMutex);
        return release;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<" ...sending\n";
        wmv_compete("bwArm","bwArm.action",this->getInstance());
        //wmv_set< std::string >("bwArm.action",this->getInstance());
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string toPick;
};

class bwFreeBehaviour : public BWBehaviour{
public:   
    bwFreeBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        toFree=instance2vector(instance)[1];
        
        //prendo la mia istanza
        myAddress = WM->getNodesByInstance(instance)[0];
        
        std::stringstream ss;
        ss<<this->getInstance()<<".done";
        
        doneVar=ss.str();
        
        //di default non ho finito
        wmv_set< double >(doneVar,0);
        
    }
    bool perceptualSchema(){
        
        bool findNew=false;
        bool noSon=false;
        
        pthread_mutex_lock(&memMutex);
        worldState=wmv_get< bw_state >("bwStream.state");
        //se ho un figlio che ha releaser falso o goal raggiunto
        if(myAddress->son.size()!=0 && (!myAddress->son[0]->releaserStatus() || 
                myAddress->son[0]->goalStatus()) ){
            //cancellalo
            remove(myAddress->son[0]);
            //trova la prossima azione
            findNew=true;
        //altrimenti, se non ho figli
        } else if(myAddress->son.size()==0){
            //trova la prossima azione
            findNew=true;
            noSon=true;
        }
        
        int i = 0;
        bool found = false;
        //mentre ho ancora pile e non ho trovato il blocco da liberare (e devo trovare una nuova azione)
        while (i < worldState.size() && !found && findNew) {
            int j = 0;
            //mentre ho ancora blocchi
            while (j < worldState[i].size()-1 && !found) {
                //se quello attuale è il blocco da liberare
                if (!found && worldState[i][j].name == toFree) {
                    //allora lo ho trovato
                    found = true;
                    action.str("");
                    //quindi metti il blocco in cima alla pila a terra
                    action<<"bwMoveOn("<<worldState[i][worldState[i].size()-1].name<<",gnd)";
                    
                }
                j++;
            }
            i++;
        }
        
        
        if(noSon && !found){
            wmv_set< double >(doneVar,1);
        } else{
            wmv_set< double >(doneVar,0);
        }
        
        pthread_mutex_unlock(&memMutex);
        
        return found;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        WM_node *mySon = myAddress->addSon(action.str());
        mySon->amplification=myAddress->amplification;
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string toFree,doneVar;
    WM_node* myAddress;
    std::stringstream action;
};

class bwPutBehaviour : public BWBehaviour{
public:   
    bwPutBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        toPut=instance2vector(instance)[1];
    }
    bool perceptualSchema(){
        bool release;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.9);
        if(wmv_get< std::string >("bwArm.hand") == toPut )
            release=true;
        else
            release=false;
        pthread_mutex_unlock(&memMutex);
        return release;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<" ...sending\n";
        wmv_compete("bwArm","bwArm.action",this->getInstance());
        //wmv_set< std::string >("bwArm.action",this->getInstance());
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string toPut;
};

class bwLeavesBehaviour : public BWBehaviour{
public:   
    bwLeavesBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
    }
    bool perceptualSchema(){
        bool release;
        pthread_mutex_lock(&memMutex);
        this->setRtm(0.9);
        toPut=wmv_get< std::string >("bwArm.hand");
        if( toPut!="" )
            release=true;
        else
            release=false;
        pthread_mutex_unlock(&memMutex);
        return release;
    }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        //std::cout<<this->getInstance()<<" ...sending\n";
        wmv_compete("bwArm","bwArm.action",this->getInstance());
        //wmv_set< std::string >("bwArm.action",this->getInstance());
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string toPut;
};

class bwArmBehaviour : public BWBehaviour{
public:   
    bwArmBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        wmv_set< std::string >("bwArm.hand","null");
        wmv_set< double >("freehand",1);
        wmv_set< std::string >("bwArm.action","null");
        
    }
    bool perceptualSchema(){
        pthread_mutex_lock(&memMutex);
        action=wmv_get< std::string >("bwArm.action");
        worldState=wmv_get< bw_state >("bwStream.state");
        
        int count=wmv_get<double>("bwArm.action.count");
        
        //azzera il vincitore ( NB se vincitore e perdente si sincronizzano l'indecisione può durare un po)
        wmv_set<double>("bwArm.action.count",0);
        WM->getNodesByInstance(this->getInstance())[0]->winner="";
        pthread_mutex_unlock(&memMutex);
        
        //std::cout<<"action: "<<action<<"\n";
        if(action!="null" && count!=0){
            return true;
        }
        else{
            return false;
        }
    }
    void motorSchema(){
        //caso pick
        if(instance2vector(action)[0]=="bwPick"){
            int i=0;
            bool found=false;
            //mentre ho ancora pile e non ho trovato il blocco da prendere
            while(i<worldState.size() && !found){
                int j=0;
                //mentre ho ancora blocchi e non ho trovato il blocco da prendere
                while(j<worldState[i].size() && !found){
                    //se quello attuale è il blocco da prendere
                    if(worldState[i][j].name==instance2vector(action)[1]){
                        found=true;
                        //cancellalo dalla pila
                        worldState[i].erase(worldState[i].begin()+j);
                        //se la pila è vuota cancella la pila
                        if(worldState[i].size()==0)
                            worldState.erase(worldState.begin()+i);
                    }
                    j++;
                }
                i++;
            }
            std::cout<<action<<" DONE, new state:\n";
            pthread_mutex_lock(&memMutex);
            wmv_set< std::string >("bwArm.hand",instance2vector(action)[1]);
            wmv_set< std::string >("bwArm.action", "null");
            wmv_set< double >("freehand",0);
            std::stringstream ss;
            ss<<"hand."<<instance2vector(action)[1];
            //std::cout<<"picked: "<<ss.str()<<"\n";
            wmv_set< double >(ss.str(),1);
            wmv_set< bw_state >("bwStream.state",worldState);
            printWM(WM->getNodesByName("bwPlan")[0]);
//            printWM(WM->getNodesByInstance(this->getInstance())[0]->father);
            pthread_mutex_unlock(&memMutex);
            bw_print(worldState);
            std::cout<<"\n";
        }
        //caso put
        else if(instance2vector(action)[0]=="bwPut"){
            
            //se il blocco va messo a terra
            if(instance2vector(action)[2]=="gnd"){
                //aggiungi una nuova pila con il solo blocco
                std::vector<block> support;
                block newBlock;
                newBlock.name=instance2vector(action)[1];
                support.push_back(newBlock);
                worldState.push_back( support );
            }
            //altrimenti cerco il blocco su cui posarlo
            else {
                int i = 0;
                bool found = false;
                //mentre ho ancora pile e non ho trovato il blocco su cui posare
                while (i < worldState.size() && !found) {
                    int j = 0;
                    //mentre ho ancora blocchi e non ho trovato il blocco su cui posare
                    while (j < worldState[i].size() && !found) {
                        //se quello attuale è il blocco su cui posare
                        if (worldState[i][j].name == instance2vector(action)[2]) {
                            found = true;
                            //aggiungilo alla pila (si suppone che sia vuoto sopra)
                            block newBlock;
                            newBlock.name = instance2vector(action)[1];
                            worldState[i].push_back(newBlock);
                        }
                        j++;
                    }
                    i++;
                }
            }
            std::cout<<action<<" DONE, new state:\n";
            pthread_mutex_lock(&memMutex);
            wmv_set< std::string >("bwArm.hand", "null");
            wmv_set< std::string >("bwArm.action", "null");
            std::stringstream ss;
            ss << "hand." << instance2vector(action)[1];
            wmv_set< double >(ss.str(), 0);
            wmv_set< double >("freehand",1);
            wmv_set< bw_state >("bwStream.state", worldState);
            printWM(WM->getNodesByName("bwPlan")[0]);
//            printWM(WM->getNodesByInstance(this->getInstance())[0]->father);
            pthread_mutex_unlock(&memMutex);
            bw_print(worldState);
            //stampa di nuovo se cambi lo stato
            if(randomChange())
                bw_print(worldState);
            std::cout<<"\n";
        }
        //caso leaves
        else if(instance2vector(action)[0]=="bwLeaves"){
            
            //aggiungi una nuova pila con il solo blocco
            std::vector<block> support;
            block newBlock;
            newBlock.name = wmv_get< std::string >("bwArm.hand");
            support.push_back(newBlock);
            worldState.push_back(support);
            
            std::cout<<action<<" DONE, new state:\n";
            pthread_mutex_lock(&memMutex);
            wmv_set< std::string >("bwArm.action", "null");
            std::stringstream ss;
            ss << "hand." << wmv_get< std::string >("bwArm.hand");
            wmv_set< double >(ss.str(), 0);
            wmv_set< double >("freehand",1);
            wmv_set< bw_state >("bwStream.state", worldState);
            wmv_set< std::string >("bwArm.hand", "null");
            printWM(WM->getNodesByName("bwPlan")[0]);
//            printWM(WM->getNodesByInstance(this->getInstance())[0]->father);
            pthread_mutex_unlock(&memMutex);
            bw_print(worldState);
        }
        else {
            std::cout<<"non so: "<<action<<"\n";
        }
        
    }
protected:
    std::string action;
};


class SatBehaviour : public Behaviour{
public:   
    SatBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        recursion=false;
    }
    void start(){
        std::string clear=this->getInstance();
        
        std::vector< std::string > falseVarList;
        std::stringstream falseVarStream;
        
        EC_ref listFromEclipse;
        EC_ref schemaFromEclipse;
        
        EC_ref constraintFromEclipse;
        EC_word constraint,constraintList;
        
        //pulisci l'istanza dai caratteri di inizio e fine lista
        clear.erase(std::remove(clear.begin(), clear.end(), '['), clear.end());
        clear.erase(std::remove(clear.begin(), clear.end(), ']'), clear.end());
        
        //prendo la mia istanza
        myAddress = WM->getNodesByInstance(this->getInstance())[0];
        
        //apri la PROLOG-list di variabili da soddisfare
        falseVarStream<<"[";
        
        //per ogni variabile da soddisfare
        for(int i=1; i<instance2vector(clear).size(); i++){
            
            std::string variable = instance2vector(clear)[i];
            bool hasNot= false;
            
            //controlla se la variabili è negata
            if(variable[0]=='-'){
                //scarta il not (ie. il simbolo -)
                variable = wmv_get<double>(variable.substr(1,variable.size()));
                hasNot=true;
            }
            
            //se la variabile è FALSA
            if( (!hasNot && wmv_get<double>(variable)==0) || 
                    (hasNot && wmv_get<double>(variable)!=0) ){
                //aggiungila alla lista di variabili false
                falseVarList.push_back(instance2vector(clear)[i]);
                
                std::cout<<"var to sat: "<<instance2vector(clear)[i]<<"\n";
                
                //se sono la prima variabile trovata
                if(falseVarList.size()==1)
                    //aggiungila alla PROLOG-list direttamente
                    falseVarStream<<instance2vector(clear)[i];
                else
                    //altrimenti aggiungi anche la virgola
                    falseVarStream<<","<<instance2vector(clear)[i];
            }
        }
        
        //chiudi la PROLOG-list
        falseVarStream<<"]";
        
        //se ho trovato delle variabili da soddisfare
        if(falseVarList.size()!=0){
            //invia ad ECLIPSE
            //std::string schemaString="getSchemaFromGoal("+(falseVarStream.str())+")";
            std::string schemaString="getSchemaFromEffect("+(falseVarStream.str())+")";
            post_goal(schemaString.c_str());
            EC_resume();
            
            //se esiste uno schema con quel goal
            if(EC_resume(EC_atom("ok"), listFromEclipse) == EC_yield){
                
                //congeda ECLIPSE
                EC_resume();
                
                EC_word schemaList(listFromEclipse);
                EC_word singleSchema;
                
                //estrai i vari elementi del releaser
                while (schemaList.is_nil()) {
                    schemaList.is_list(singleSchema, schemaList);
                    if(instance2vector(functor2string(singleSchema))[0]!="sat") {
                        alternatives.push_back(functor2string(singleSchema));
                    }
                }
                //se lo schema trovato è diverso da me
                if(alternatives.size() != 0) {
                    
                    //crea aggiungilo come primo figlio (toDo)
                    toDo = myAddress->addSon(alternatives[0]);
                    alternatives.erase(alternatives.begin());
                    
                    std::cout << this->getInstance() << "-init: " << toDo->instance << " to do\n";
                    
                    //controlla se lo schema ha dei vincoli
                    std::string constraintString = "getConstraint(" + toDo->instance + ")";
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
                            toDo->releaser.push_back(functor2string(constraint));
                        }
                    }
                    
                    //eredita la mia amplificazione
                    toDo->amplification=myAddress->amplification;

                    //congeda ECLIPSE
                    EC_resume();
                }
                //altrimenti, lo schema trovato sono io
                else{
                    //mi rimuovo dalla WM (ie. serve un PLAN perchè non conosco la soluzione)
                    remove(myAddress);
                    std::cout << this->getInstance() << " FAIL: schema not found!\n";
                }
            }
            //altrimenti, se non esiste uno schema che soddisfa quelle variabili
            else{
                //mi rimuovo dalla WM (ie. serve un PLAN perchè non conosco la soluzione)
                remove(myAddress);
                std::cout<<this->getInstance()<<" FAIL: schema not found!!!\n";
            }
            
        }
        //altrimenti, se non ci sono variabili da soddisfare
        else {
            //mi rimuovo dalla WM
            remove(myAddress);
            std::cout << this->getInstance() << " TRIVIAL-DONE: no variables to satisfy!\n";
        }
        
    }
    bool perceptualSchema(){
        //se non succede nulla attiva il motor schema
        bool release=true;
        
        pthread_mutex_lock(&memMutex);
        if(dead()) return false;
        //per ogni nodo figlio (in realtà è solo 1: l'altro è sempre TRUE, se fallisce si rimuove da solo)
        for(int i=0; i<myAddress->son.size(); i++){
            //se almeno uno non è completo e sta lavorando
            if(!myAddress->son[i]->goalStatus() && myAddress->son[i]->isWorking()){
                //continua ad aspettare
                release=false;
            }
        }
        pthread_mutex_unlock(&memMutex);
        return release;
    }
    void motorSchema(){
//        std::cout<<this->getInstance()<<"-motor: "<<recursion<<"\n";
        pthread_mutex_lock(&memMutex);
        if(dead()) return;
        
        //se non ho già richiamato un sat ricorsivo
        if(!recursion && toDo!=NULL){
            
            WM_node* toSat;
            std::cout<<this->getInstance()<<"-motor: "<<toDo->instance<<" notWork\n";
            //se il releaser del nodo da soddisfare è vero
            if(toDo->releaserStatus() && toDo->son.size()!=0){
                
//                std::cout<<this->getInstance()<<"-motor: after if\n";
                //allora qualche suo figlio deve avere releaser falso
                bool found=false;
                int i=0;
                
                //cerca un figlio con lo stesso goal del nodo da soddisfare
                while(!found && i<toDo->son.size()){
                    //confronto il goal 
                    found=strvCompare(toDo->goal,toDo->son[i]->goal);
                    //se il goal è uguale
                    if(found)
                        //allora questo è il nuovo nodo da soddisfare
                        toSat=toDo->son[i];
                    //incrementa
                    i++;
                }
            }
            //altrimenti, se il releaser è vero
            else
                //io sono il nodo da soddisfare
                toSat=toDo;
            
            //se ho trovato un nuovo nodo da soddisfare
            if(toSat!=NULL){
                
//                std::cout<<"sat-motor: "<<toSat->instance<<" to satisfy\n";
                
                std::stringstream subSatString;
                
                //genera un nuovo sat per il nodo da soddisfare
                subSatString<<"sat("<<getReleaserList(toSat)<<")";
                
//                std::cout<<"sat-motor: "<<subSatString.str()<<"\n";
                
                //aggiungi il sat ricorsivo
                WM_node* newSat=myAddress->addSon(subSatString.str());
                
                //eredita la mia amplificazione
                newSat->amplification=myAddress->amplification;

                //ho chiamato il sat ricorsivo
                recursion = true;
            }
            //altrimenti, se non ho trovato un nodo da soddisfare
            else{
                //allora ho fallito (ie. non esiste un sottonodo con lo stesso goal di toDo)
                remove(myAddress);
                std::cout << this->getInstance() << " FAIL: no subgoal to satisfy\n";
            }
        }
        //altrimenti se ho già chiamato un sat ricorsivo
        else if(recursion){
            //allora ho fallito
            std::cout<<this->getInstance()<<" FAIL: not able to satisfy variables ..try alternative\n";
            if(alternatives.size() != 0){
                remove(toDo);
                
                std::stringstream subSatString;
                
                //genera un nuovo sat per il nodo da soddisfare
                subSatString<<"sat("<<alternatives[0]<<")";
                alternatives.erase(alternatives.begin());
                
//                std::cout<<"sat-motor: "<<subSatString.str()<<"\n";
                
                //aggiungi il sat ricorsivo
                WM_node* newSat=myAddress->addSon(subSatString.str());
                
                //eredita la mia amplificazione
                newSat->amplification=myAddress->amplification;

                //resetta il sat ricorsivo
                recursion = false;
                
                
            }
            else
                remove(myAddress);
        }
        //altrimenti toDo è stato deallocato (non so perchè)
        else{
            //allora ho fallito
            remove(myAddress);
            std::cout<<this->getInstance()<<" FAIL: son lost!\n";
        }
        
        pthread_mutex_unlock(&memMutex);
//        std::cout<<this->getInstance()<<"-motor: end\n";
    }
    void exit(){
        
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
    /**
     * controlla se vec2 contiene tutti gli elementi di vec1
     * 
     * @param vec1,vec2 vettori da controllare
     * @return true gli elementi di vec1 sono contenuti in vec2
     */
    bool strvCompare(std::vector < std::string > vec1, std::vector < std::string > vec2){
        
        bool found=false;
        int j=0;
        
        //scorciatoia: vec2 è più piccolo
        if(vec1.size()>vec2.size())
            //allora non può contenere vec1
            return false;
        
        //per ogni elemento del primo vettore
        for(int i=0; i<vec1.size(); i++){
            found=false;
            j=0;
            //finche non lo trovo oppure non finisco il secondo vettore
            while(!found && j<vec2.size()){
                //se i due elementi sono uguali
                if(vec1[i]==vec2[j])
                    //allora ho trovato l'elemento
                    found=true;
                //incrementa
                j++;
            }
            
            //se sono uscito dal ciclo e non ho trovato l'elemento
            if(!found)
                //allora i vettori sono diversi
                return false;
        }
        
        //se arrivo fin qui i vettori sono uguali
        return true;
    }
protected:
    WM_node* myAddress;
    WM_node* toDo;
    bool recursion;
    std::vector < std::string > alternatives;
};

#endif	/* BLOCKWORLD_H */

