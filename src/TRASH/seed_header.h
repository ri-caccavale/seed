/* 
 * File:   seed_header.h
 * Author: hargalaten
 *
 * Created on 12 dicembre 2012, 15.45
 */

#ifndef SEED_HEADER_H
#define	SEED_HEADER_H

#include <iostream>
#include <pthread.h>
#include "eclipseclass.h"
#include <string>
#include <map>
#include <math.h>
#include <time.h>
#include <fstream>
#include "ros/ros.h"
#include "std_msgs/String.h"
#include "std_msgs/Float32.h"
#include "std_msgs/UInt32.h"
#include "opencv/cv.h"
#include "opencv2/opencv.hpp"
#include "opencv2/ml/ml.hpp"
#include "boost/random.hpp"
#include <execinfo.h>
#include <signal.h>
#include <ros/package.h>
#include "sensor_msgs/Joy.h"

#include "utils/seed_geometry.h"
#include "utils/seed_debug.h"
#include "utils/seed_time.h"
#include "utils/seed_cv.h"

#include "WM.h"

#define QUIESCENCE 2
#define SEED_DEFAULT_RTM 1
#define MSECOND 1000000
#define PRECISION 10000

#define TELEOLOGY_EMP 1

using namespace seed;

double rtod(double);
double dtor(double);

extern std::string SYS_HOME_PATH;
extern std::string SEED_HOME_PATH;


extern pthread_mutex_t memMutex;
extern std::string agentName;

//FUNZIONI DI SUPPORTO
std::string functor2string(EC_word);

std::vector<std::string> instance2vector(std::string);

void printList(EC_word);

std::vector<std::string> readList(EC_word);

EC_word writeList(std::vector<std::string>);


extern WM_var WMV;

extern WM_node *WM;



//FUNZIONI GLOBALI

void printSchemaList(EC_word);

bool wakeUp(std::string, std::string);

void loadSemantics(EC_word, WM_node*);

void printWM(WM_node *);

void remove(WM_node * node);

void engineSend(double, double, double, std::string);

void *execution(void *);

bool dead();

std::vector<WM_node *> sortNodes(std::vector<WM_node *>);

class Behaviour {
public:

    Behaviour() {
        oldPeriod = 0;
        oldStimulus = 0;
    }
    //funzione di uscita del behaviour
    virtual void exit() = 0;
    //funzione di ingresso del behaviour
    virtual void start() = 0;
    //schema percettivo del behaviour (ritorna lo stato del releaser interno)
    virtual bool perceptualSchema() = 0;
    //schema motorio del behaviour
    virtual void motorSchema() = 0;

    //update del ritmo (inteso come periodo di attesa)
    void updateRtm(double affordance, double max, double min) {
        //retta passante per (min,0.1) e (max,1)
        double m = 9 / ((max - min)*10);
        double q = -((9 * min) / (10 * (max - min))) + 0.1;
        
        double result;
        
        if (affordance > min)
            if (((m * affordance) + q) > 1)
                result = SEED_DEFAULT_RTM;
            else
                result = (m * affordance) + q;
        else
            result = (m * min) + q;
        
//        //BOTTOM-UP FUORI DAL LEARNING
//        if(emp == 0)
//            emp = result;
//        else
//            emp = result/emp;
        
        //BOTTOM-UP NEL LEARNING
        setSelfContribution(1-result);
        
        //double emp = WM->getNodesByInstance(this->getInstance())[0]->emphasis();
        
        double emp = WM->getInstanceEmphasis(this->getInstance());
        this->setEmphasis(emp);
        
        if(emp <= 0)
            emp = 1;
        else
            emp = 1/emp;
        
        if( emp > 1 )
            setRtm(1);
        else if( emp < 0.01 )
            setRtm(0.01);
        else
            setRtm(emp);
        
        this->updated = true;
    }
/*
    //funzione di aggiornamento del periodo con legge di weber e soglia
    // il max diventa la soglia oltre il quale lo stimolo viene percepito
    //ATTENZIONE: qui il ritmo non viene integrato con la magnitudine
    void updateRtm_weber2(double newStimulus, double maxStimulus, double minStimulus) {
        //retta passante per (min,0.1) e (max,1)
        //double newPeriod=0.01;
        double newPeriod = 1;
        double newRelevance;

        //k neutra per prova
        k_weber = 1;

        if (oldStimulus != 0 && newStimulus < maxStimulus) {

            if (newStimulus != 0 && newStimulus <= oldStimulus) //&& newStimulus > minStimulus)
                newRelevance = k_weber * ((oldStimulus - newStimulus) / newStimulus);
            else if (newStimulus > oldStimulus)
                newRelevance = -k_weber * ((newStimulus - oldStimulus) / oldStimulus);
            else
                newRelevance = oldPeriod;

            newPeriod = oldPeriod - newRelevance;

            if (newPeriod < 0.01)
                newPeriod = 0.01;
            else if (newPeriod > 1)
                newPeriod = 1;
        }

        setRtm(newPeriod);

        //        std::cout<<oldPeriod<<" >> "<<oldStimulus<<" -> "<<newStimulus<<" >> "<<this->getRtm()<<"\n";

        oldStimulus = newStimulus;
        oldPeriod = this->getRtm();
    }
    //funzione di aggiornamento della frequenza con legge di Weber
    //  gli ultimi 2 parametri sono fittizi servono solo per evitare di modificare le chiamate a funzione
    //ATTENZIONE: qui il ritmo non viene integrato con la magnitudine

    void updateRtm_weber(double newStimulus, double fake1, double fake2) {

        //double newPeriod=0.01;
        double newPeriod = 1;
        double newRelevance;

        //k neutra per prova
        k_weber = 1;

        if (oldStimulus != 0) {
            //            if( (oldFeature - newFeature) >= 0 )
            //                newDelta = ( (oldFeature - newFeature) / oldFeature ) / oldRtm;
            //            else
            //                newDelta = oldRtm / ( (oldFeature - newFeature) / oldFeature );

            //newRelevance = k_weber * ( (oldStimulus - newStimulus) / oldStimulus);

            newRelevance = k_weber * ((oldStimulus - newStimulus) / newStimulus);

            newPeriod = oldPeriod - newRelevance;

            if (newPeriod < 0.01)
                newPeriod = 0.01;
            else if (newPeriod > 1)
                newPeriod = 1;
        }

        setRtm(newPeriod);

        //        std::cout<<oldPeriod<<" >> "<<oldStimulus<<" -> "<<newStimulus<<" >> "<<this->getRtm()<<"\n";

        oldStimulus = newStimulus;
        oldPeriod = this->getRtm();
    }
 */

    void setSelfContribution(double c){
        std::vector<WM_node *> nodes = WM->getNodesByInstance(this->getInstance());
        for (int i = 0; i < nodes.size(); i++) {
            if(nodes[i]->contribution[this->getName()] == NULL)
                nodes[i]->contribution[this->getName()] = new double(c);
            else
                *(nodes[i]->contribution[this->getName()]) = c;
        }
    }
    
    void setContribution(std::string source, std::string target, double c){
        std::vector<WM_node *> nodes = WM->getNodesByInstance(target);
        c=c/nodes.size(); //quando si contribuisce ad una generica istanza il contributo va diviso
        for (int i = 0; i < nodes.size(); i++) {
            if(nodes[i]->contribution[source] == NULL)
                nodes[i]->contribution[source] = new double(c);
            else
                *(nodes[i]->contribution[source]) = c;
        }
    }
    
    //ritorna il nuovo contributo calcolato
    double addContribution(std::string source, std::string target, double c){
        double newContribute = c;
        std::vector<WM_node *> nodes = WM->getNodesByInstance(target);
        for (int i = 0; i < nodes.size(); i++) {
            if(nodes[i]->contribution[source] == NULL)
                nodes[i]->contribution[source] = new double(c);
            else {
                *(nodes[i]->contribution[source]) += c;
                newContribute = *(nodes[i]->contribution[source]);
            }
        }
        return newContribute;
    }
    
    double getRtm() {
        return behaviourRtm;
    }

    void setDefaultRtm() {

        double newRtm = 1;
        
        pthread_mutex_lock(&memMutex);
        
        if(dead()){
            std::cout<<this->getInstance()<<"\n";
            return;
        }
        
        std::vector<WM_node*> app = WM->getNodesByInstance(getInstance());
        
        updated = true;

        //double emph = app[0]->emphasis();
        double emph = WM->getInstanceEmphasis(this->getInstance());
        this->setEmphasis(emph);

        if (emph != 0)
            newRtm = 1 / emph;


        int trun = (int) (newRtm * PRECISION);
        behaviourRtm = ((double) trun) / PRECISION;

        //comunica alla WM lo stato del ritmo (per eventuali stampe)
        for (int i = 0; i < app.size(); i++)
            app[i]->rtm = behaviourRtm;
        

        pthread_mutex_unlock(&memMutex);
    }

    void setRtm(double newRtm) {

        updated = true;

        int trun = (int) (newRtm * PRECISION);
        behaviourRtm = ((double) trun) / PRECISION;

        //comunica alla WM lo stato del ritmo (per eventuali stampe)
        if (WM != NULL) {
            std::vector<WM_node*> app = WM->getNodesByInstance(getInstance());
            for (int i = 0; i < app.size(); i++)
                app[i]->rtm = behaviourRtm;
        }


        //quando si è in quiescenza non aspettare 2 secondi!!
        if (behaviourRtm == QUIESCENCE)
            behaviourRtm = SEED_DEFAULT_RTM;
    }

    void setBehaviourRtm(double newRtm) {

        int trun = (int) (newRtm * PRECISION);
        behaviourRtm = ((double) trun) / PRECISION;

    }

    double getEmphasis() {
        return behaviourEmphasis;
    }

    void setEmphasis(double newEmp) {
        behaviourEmphasis = newEmp;
    }
    //setta il nome del behaviour

    void setName(std::string newName) {
        behaviourName = newName;
    }
    //restituisce il nome del behaviour, compreso di parametri

    std::string getName() {
        return behaviourName;
    }
    //setta l'istanza del behaviour (nome+parametri)

    void setInstance(std::string newInstance) {
        behaviourInstance = newInstance;
    }
    //restituisce l'istanza del behaviour, compreso di parametri

    std::string getInstance() {
        return behaviourInstance;
    }

    void setReleaser(bool r) {
        releaser = r;
    }

    bool getReleaser() {
        return releaser;
    }

    double getStimulus() {
        return oldStimulus;
    }

    double setStimulus(double s) {
        oldStimulus = s;
    }

    bool isUpdated() {
        return updated;
    }
    
    bool isBackground() {
        return background;
    }

    /**
     * 
     * @param instances vettore delle istanze da amplificare
     * 
     */
    void amplifyAllInstances(std::string source, std::vector<WM_node *> instances) {
        //per ogni istanza
        for (int i = 0; i < instances.size(); i++)
            //se l'istanza è rilasciata
            if (instances[i]->isBranchReleased()) {
                //incrementane il contatore dei goal raggiunti
                instances[i]->goalCount++;
                //radice del sottoalbero da amplificare
                (instances[i]->father)->amplify(source, 1);
            }
    }

    
    /**
     * funzione di modifica delle variabili in ambito protetto
     * può essere utilizzata per modificare i valori degli attuatori
     * se la risorsa è disponibile il valore viene inviato (sommandolo
     * ad altri se necessario), altrimenti la funzione non ha effetto.
     * 
     * @param receiver: istanza del behaviour da contattare
     *  se NULL il sistema considera la variabile da modificare
     *  come non condivisa (modificandola direttamete)
     * @param var: nome della variabile di sistema da modificare
     * @param value: valore da inserire nella variabile
     * 
     * @return 1 se il valore è stato inviato, -1 se è stato parzialmente inviato
     *  (ie. non è stato il primo a scrivere), 0 altrimenti
     */
    template<class T>
    int send_average(std::string receiver, std::string var, T value) {
        
        if(this->background && var[0]!= '#')
            var = "#" + var;
        //se il ricevente è nullo la variabile non è condivisa
        if (receiver == "") {
            //modifica la variabile direttamente ed esci
            wmv_set<T>(var, value);
            return 1;
        }
        double double_type, count;
        int out = 1;

        if (WM == NULL)
            return 0;

        //recupera il nodo che corrisponde al ricevitore
        std::vector< WM_node*> recNode = WM->getNodesByInstance(receiver);
        //recupera la lista dei nodi vincitore
        //std::vector< WM_node*> winnerNodes = WM->getNodesByInstance(recNode[0]->winner);
        std::vector< WM_node*> winnerNodes = WM->getNodesByInstance(wmv_get<std::string>(var + ".winner"));
        
        //se il ricevitore non è istanziato esci senza inviare
        if (recNode.size() == 0) return 0;

        //        std::cout<<"sending, "<<this->getInstance()<<", "<<this->getRtm()<<"\n";

            //modifica la variabile
        count = wmv_get<double>(var + ".count");

        std::vector<seed::contention_couple> contList = wmv_get< std::vector<seed::contention_couple> >(var + ".contention");
        std::vector< T > valueList = wmv_get< std::vector<T> >(var + ".values");
        double totalEmp = wmv_get< double >(var + ".totalEmp");

        //se il vincitore non è vuoto e non sono io (ie. ho appena vinto la competizione)
        if (count != 0 ) {

            //se ho già scritto aggiorna i miei dati già scritti
            for (int i = 0; i < contList.size(); i++) {
                if ( contList[i].instance == this->getInstance() ) {
                    totalEmp = totalEmp - contList[i].emp + this->getEmphasis();
                    contList[i].emp = this->getEmphasis();
                    valueList[i] = value;

                    wmv_set< std::vector<seed::contention_couple> >(var + ".contention", contList);
                    wmv_set< std::vector<T> >(var + ".values", valueList);
                    wmv_set<double>(var + ".totalEmp", totalEmp);

                    return 1;
                }
            }
            
            //se il tipo T è double
            if (typeid (T) == typeid (double_type)) {

                //LEARNING
                //calcola la media dei valori
                T old = wmv_get<T>(var);
                T sum = old + value;

                wmv_set<T>(var, sum);
                //ritorna -1 perchè il valore è parzialmente scritto
                out = -1;
            }//altrimenti
            else {
                //setta la nuova variabile
                wmv_set<T>(var, value);
                out = 1;
            }
        }//altrimenti (ie. sono il primo a scrivere oppure continuo ad essere il vincitore)
        else {
            //modifica direttamente la variabile

            valueList.clear();
            contList.clear();
            totalEmp = 0;

            wmv_set<T>(var, value);
            count = 0;
            out = 1;
        }

        seed::contention_couple appCouple;
        appCouple.instance = this->getInstance();
        appCouple.emp = this->getEmphasis();
        valueList.push_back(value);
        contList.push_back(appCouple);
        totalEmp += this->getEmphasis();

        //aumenta il contatore della variabile
        count++;
        wmv_set<double>(var + ".count", count);

        wmv_set< std::vector<seed::contention_couple> >(var + ".contention", contList);
        wmv_set< std::vector<T> >(var + ".values", valueList);
        wmv_set<double>(var + ".totalEmp", totalEmp);


        if (wmv_get<std::string>(var + ".winner") != this->getInstance())
            wmv_set<std::string>(var + ".oldWinner", wmv_get<std::string>(var + ".winner"));

        wmv_set<std::string>(var + ".winner", this->getInstance());

        //std::cout<<this->getInstance()<<" sended "<<value<<" to "<<receiver<<"\n";
        return out;
    }
    
    /**
     * funzione di modifica delle variabili in ambito protetto
     * può essere utilizzata per modificare i valori degli attuatori
     * se la risorsa è disponibile il valore viene inviato (sommandolo
     * ad altri se necessario), altrimenti la funzione non ha effetto.
     * 
     * @param receiver: istanza del behaviour da contattare
     *  se NULL il sistema considera la variabile da modificare
     *  come non condivisa (modificandola direttamete)
     * @param var: nome della variabile di sistema da modificare
     * @param value: valore da inserire nella variabile
     * 
     * @return 1 se il valore è stato inviato, -1 se è stato parzialmente inviato
     *  (ie. non è stato il primo a scrivere), 0 altrimenti
     */
    template<class T>
    int wmv_compete(std::string receiver, std::string var, T value) {
        
        if(this->background && var[0]!= '#')
            var = "#" + var;
        //se il ricevente è nullo la variabile non è condivisa
        if (receiver == "") {
            //modifica la variabile direttamente ed esci
            wmv_set<T>(var, value);
            return 1;
        }
        double double_type, count;
        int out = 1;

        if (WM == NULL)
            return 0;

        //recupera il nodo che corrisponde al ricevitore
        std::vector< WM_node*> recNode = WM->getNodesByInstance(receiver);
        //recupera la lista dei nodi vincitore
        //std::vector< WM_node*> winnerNodes = WM->getNodesByInstance(recNode[0]->winner);
        std::vector< WM_node*> winnerNodes = WM->getNodesByInstance(wmv_get<std::string>(var + ".winner"));
        
        //se il ricevitore non è istanziato esci senza inviare
        if (recNode.size() == 0) return 0;

        //        std::cout<<"sending, "<<this->getInstance()<<", "<<this->getRtm()<<"\n";
        
        count = wmv_get<double>(var + ".count");

        std::vector<seed::contention_couple> contList = wmv_get< std::vector<seed::contention_couple> >(var + ".contention");
        std::vector< T > valueList = wmv_get< std::vector<T> >(var + ".values");
        double totalEmp = wmv_get< double >(var + ".totalEmp");
        

        //se il vinctore non esiste (ie. ricevitore libero o vincitore rimosso)
        if (winnerNodes.size() == 0 ||
                //oppure sono io il vincitore
                winnerNodes[0]->instance == this->getInstance() ||
                //oppure sono meglio del vincitore
                winnerNodes[0]->rtm == QUIESCENCE || !WM->isReleased(winnerNodes[0]->instance) ||
                this->getEmphasis() > WM->getInstanceEmphasis(winnerNodes[0]->instance)) {
                //winnerNodes[0]->rtm>this->getRtm() ||
                //(this->getRtm() == 0.01 && this->getEmphasis() > WM->getInstanceEmphasis(winnerNodes[0]->instance))) {

            //se il vincitore non è vuoto e non sono io (ie. ho appena vinto la competizione)
            if (winnerNodes.size() != 0 && winnerNodes[0]->instance != this->getInstance()) {
                //se il tipo T è double
                if (typeid (T) == typeid (double_type)) {
                    //BEFORE LEARNING
//                    //calcola la media dei valori
//                    T old = wmv_get<T>(var);
//                    T sum = old + value;
//                    wmv_set<T>(var, sum);
//                    //ritorna -1 perchè il valore è parzialmente scritto
//                    out = -1;
                    
                    //LEARNING
                    //calcola la media dei valori
                    T old = wmv_get<T>(var);
                    T sum = old + value;
                            
                    wmv_set<T>(var, sum);
                    //ritorna -1 perchè il valore è parzialmente scritto
                    out = -1;
                }//altrimenti
                else {
                    //setta la nuova variabile
                    wmv_set<T>(var, value);
                    out = 1;
                }
            }//altrimenti (ie. sono il primo a scrivere oppure continuo ad essere il vincitore)
            else {
                //modifica direttamente la variabile
                
                valueList.clear();
                contList.clear();
                totalEmp = 0;
                
                wmv_set<T>(var, value);
                count = 0;
                out = 1;
            }
            
            //aumenta il contatore della variabile
            count++;
            wmv_set<double>(var + ".count", count);

            if (wmv_get<std::string>(var + ".winner") != this->getInstance())
                wmv_set<std::string>(var + ".oldWinner", wmv_get<std::string>(var + ".winner"));

            wmv_set<std::string>(var + ".winner", this->getInstance());
            
        }//            std::cout<<this->getInstance()<<" "<<var<<"="<<value<<" count:"<<count<<"\n";
        else 
            out = 0;
        
        //se ho già scritto aggiorna i miei dati già scritti
        for (int i = 0; i < contList.size(); i++) {
            if (contList[i].instance == this->getInstance()) {
                totalEmp = totalEmp - contList[i].emp + this->getEmphasis();
                contList[i].emp = this->getEmphasis();
                valueList[i] = value;

                wmv_set< std::vector<seed::contention_couple> >(var + ".contention", contList);
                wmv_set< std::vector<T> >(var + ".values", valueList);
                wmv_set<double>(var + ".totalEmp", totalEmp);

                return out;
            }
        }
        
        seed::contention_couple appCouple;
        appCouple.instance = this->getInstance();
        appCouple.emp = this->getEmphasis();
        valueList.push_back(value);
        contList.push_back(appCouple);
        totalEmp += this->getEmphasis();

        wmv_set< std::vector<seed::contention_couple> >(var + ".contention", contList);
        wmv_set< std::vector<T> >(var + ".values", valueList);
        wmv_set<double>(var + ".totalEmp", totalEmp);
        
        
            

        //std::cout<<this->getInstance()<<" sended "<<value<<" to "<<receiver<<"\n";
        return out;
    }

    bool isFreezed() {
        bool result = false;
        pthread_mutex_lock(&memMutex);
        if (dead())
            return false;
        if (WM->isReleased("freeze(" + this->getInstance() + ")"))
            result = true;
            //questo ELSE è stato aggiunto per bloccare i sottoschemi di PLAN
        else {
            int i = 0;
            //finche ci sono schemi e sono freezzati
            while (i < WM->getNodesByInstance(this->getInstance()).size() && WM->getNodesByInstance(this->getInstance())[i]->freezed)
                //incrementa
                i++;
            //se ho controllato tutti i figli (ie. erano tutti freezzati)
            if (i == WM->getNodesByInstance(this->getInstance()).size())
                //allora sono freezzato
                result = true;
        }

        pthread_mutex_unlock(&memMutex);
    }

    /** funzione di settaggio del releaser interno nei nodi della WM
     * 
     * @param ir: releaser interno del processo, viene dato in output
     *      dallo schema percettivo.
     * 
     * NB. prima di eseguire questa funzione va lockato il semaforo della
     *      WM.
     */
    void setNodeInternalReleaser(bool ir) {
        for (int i = 0; i < myNodeList.size(); i++) {
            myNodeList[i]->internalReleaser = ir;
        }
    }
    
    /** funzione per la scrittura del file di debug (PROJ/debug/instance)
     * 
     * @param s: stringa da scrivere nel file di debug
     */
    void debug_write(std::string filename ,std::string s) {
        std::ofstream file;
        std::string path = "/home/phoenix/catkin_ws/src/seed_learn/src/debug/" + filename;
        file.open(path.c_str(),std::ios::app);
        file<<s;
        file.close();
    }

    /** funzione di controllo del behaviour in WM
     * 
     * @return TRUE se il behaviour è presente in WM
     * 
     * inoltre, setta il behaviourInstance e behaviourRtm sulla base
     * del nodo eventualmente trovato
     */
    bool perceptWM() {
        std::vector<WM_node*> me;
        bool result = false;

        pthread_mutex_lock(&memMutex);

        if (WM == NULL) {
            pthread_mutex_unlock(&memMutex);
            return false;
        }
        //controlla se sono in memoria
        me = WM->getNodesByInstance(getInstance());
        myNodeList = me;

        //se sono in memoria
        if (me.size() != 0) {
            //ritorna true
            result = true;

            //se il releaser è disattivo
            if (!WM->isReleased(getInstance()) ||
                    //oppure sono teleologico ed ho raggiunto il goal
                    (me[0]->teleological && me[0]->goalStatus())) {
                //inibisci lo schema motorio
                setRtm(QUIESCENCE);
                setReleaser(false);
            }//altrimenti sono rilasciato
            else {
                setEmphasis(WM->getInstanceEmphasis(getInstance()));
                
                setReleaser(true);
            }

        }
        int i=0;
        while(i<me.size() && me[i]->background)
            i++;
        
        if(i == me.size())
            this->background = true;
        else
            this->background = false;

        //inizializza a false, verrà messa a true se qualcuno chiama updateRtm
        this->updated = false;

        pthread_mutex_unlock(&memMutex);
        //altrimenti NON sono in memoria e ritorna false       
        return result;
    }
private:
    std::string behaviourName;
    std::string behaviourInstance;
    //rhythm of the behavior given from WM
    double behaviourRtm;
//    //TODO:
//    //frequence of behavior activation (if not specified frequence == behaviorRtm)
//    double frequence; //Hz
    double behaviourEmphasis;
    bool releaser;
    //true se il rtm è stato aggiornato
    bool updated;
    //lista dei nodi associati al processo
    std::vector< WM_node * > myNodeList;

    //updateRtm Weber law
    double oldStimulus;
    double oldPeriod;
    double k_weber;
    
    //vero se tutti i nodi del behavior sono in background
    bool background;
};

class AliveBehaviour : public Behaviour {
public:

    AliveBehaviour(std::string name) {
        setName(name);
        setInstance(name);
        setRtm(QUIESCENCE);
    }

    bool perceptualSchema() {
        return true;
    }

    void motorSchema() {
        WM_node* expNode;
        std::string goalString;
        EC_ref semanticFromEclipse, goalFromEclipse;
        EC_ref schemaInstance;
        EC_word goal, goalList;

        pthread_mutex_lock(&memMutex);

        if (dead())
            return;
        //per adesso si mette un ritmo di default
        setRtm(0.01);
        //amplifica gli eventuali nodi
        WM->amplifyNodes();
        //se esiste un nodo da espandere
        if ((expNode = WM->getExpandableNode()) != NULL) {
            
            //espandi il nodo (motor schema)
//                        std::cout<<"EXPAND: "<<expNode->instance<<"\n";
//            if (expNode->father != NULL) {
//                expNode->magnitude = ((expNode->father->magnitude)*(expNode->ltMagnitude)) / expNode->father->son.size();
//                //expNode->amplification=(expNode->father->amplification)/expNode->father->son.size();
//            }
            //richiedi ad ECLIPSE la definizione semantica dello schema
            goalString = "getSemantics(" + (expNode->instance) + ")";
            post_goal(goalString.c_str());
            EC_resume();

            //se la risposta non è una definizione semantica
            if (EC_resume(EC_atom("ok"), semanticFromEclipse) != EC_yield) {
                //rimuovi il nodo
                std::cout << "SYSTEM: no semantic for " << expNode->instance << "\n";
                remove(expNode);
            }//altrimenti espando il nodo
            else {
                semanticFromEclipse.cut_to();
                //se non vi sono altre istanze sveglie
                if (!(WM->isAwake(expNode->instance))){
                    //prova ad allocare il thread
                    if (wakeUp(expNode->name, expNode->instance))
                        //se lo hai allocato allora è concreto
                        expNode->abstract = false;
                    else {
                        //std::cout<<"SYSTEM: "<<expNode->instance<<" ABSTRACT!\n";
                        //altrimenti è astratto
                        expNode->abstract = true;
                    } 
                } else
                    //altrimenti (ie. esiste una istanza concreta sveglia) è concreto
                    expNode->abstract = false;
//                std::cout<<"loadSemantic of "<<expNode->instance<<"\n";
                //altrimenti carica la semantica dello schema nella WM
                if (EC_word(semanticFromEclipse).is_nil()) {
                    loadSemantics(EC_word(semanticFromEclipse), expNode);
                }
//                std::cout<<"loadSemantic of "<<expNode->instance<<" done\n";

                //congeda ECLIPSE
                EC_resume();
                
                //carica i pesi per il learning
                expNode->loadWeights();

//                //aggiungi l'istanza come contributo
//                std::vector<std::string> app_inst = instance2vector(expNode->instance);
//                std::stringstream app_ss;
//                for(int i=1; i<app_inst.size(); i++){
//                    app_ss<<i<<":"<<app_inst[i];
//                    //la somma dei contributi dall'istanza deve fare 1!
//                    addContribution(app_ss.str(),expNode->instance, 1/(app_inst.size()-1) );
//                    app_ss.str("");
//                }
//                //se il nodo non ha argomenti allora si potenzia di 1 per rendere la competizione fair
//                //  altrimenti i nodi con tanti argomenti vengono potenziati troppo!
//                if(app_inst.size()==1)
//                    addContribution(expNode->instance,expNode->instance, 1);

                //richiedi ad ECLIPSE il goal dell'istanza
                goalString = "getGoal(" + (expNode->instance) + ")";
                post_goal(goalString.c_str());
                EC_resume();

                //se esiste un goal per l'istanza
                if (EC_resume(EC_atom("ok"), goalFromEclipse) == EC_yield) {
                    expNode->teleological = true;
                    goalList = EC_word(goalFromEclipse);
                    //estrai i vari elementi del goal
                    while (goalList.is_nil()) {
                        goalList.is_list(goal, goalList);
                        //std::cout<<"coal: "<<functor2string(goal)<<"\n";
                        expNode->goal.push_back(functor2string(goal));
                    }
                } else
                    expNode->teleological = false;

                //congeda ECLIPSE
                EC_resume();

                expNode->expanded = true;
                wmv_set<std::string>("alive", expNode->instance);
            }

            //            std::cout<<"...DONE\n";
        }

        //aggiorna la magnitudine dei nodi dopo l'inserimento
        //WM->updateMagnitude();
        pthread_mutex_unlock(&memMutex);
    }

    void start() {
        std::cout << "SYSTEM: hello world!\n";
    }

    void exit() {
        std::cout << "SYSTEM: bye\n";
        ec_cleanup();
    }
};

#endif	/* SEED_HEADER_H */

