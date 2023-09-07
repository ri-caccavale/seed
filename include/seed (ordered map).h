/*
 * File:   seed_header.h
 * Author: hargalaten
 *
 * Created on 12 dicembre 2012, 15.45
 */

#ifndef SEED_H
#define	SEED_H

#include <iostream>
#include <pthread.h>
#include "eclipseclass.h"
#include <string>
#include <map> //this is generally slower than unordered_map!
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
//#include "utils/seed_cv.h"
#include "utils/seed_ros.h"

#define QUIESCENCE 2
#define SEED_DEFAULT_RTM 1
#define MSECOND 1000000
#define PRECISION 10000

#define TELEOLOGY_EMP 1

namespace seed{

double rtod(double);
double dtor(double);

extern std::string SYS_HOME_PATH;
extern std::string SEED_HOME_PATH;

extern pthread_mutex_t memMutex;
extern std::string agentName;


// **** **** **** **** WM && WMV **** **** **** **** //


#define SEED_DEFAULT_WEIGHT 1
#define TELEOLOGY_EMP 1

typedef struct contention_couple {
    std::string instance;
    double emp;
} contention_couple;


//DEFINIZIONE DELLE CLASSI

//HashMap delle variabili nella memoria di lavoro

class WM_var {
public:
    WM_var() {
    }

    WM_var(std::map<std::string, void*> m) {
        this->p = m;
    }

    template<class T>
    void set(std::string id, T value) {
        //std::cout<<"setting "<<id<<": "<< value <<"\n";

        if (p.find(id) != p.end())
            //free(p.find(id)->second);
            delete (T*)p.find(id)->second;

        T *point = new T();
        *point = value;
        p[id] = (void*) point;
        //std::cout<<"setDone "<<id<<": "<< *((T*) p[id]) <<"\n";

    }

    template<class T>
    T get(std::string id) {
        //std::cout<<"getting "<<id<<"\n";
        if (p.find(id) != p.end() && p[id] != NULL) {
            //std::cout<<"getDone "<<id<<": "<<*((T *) p[id])<<"\n";
            return *((T *) p[id]);
        } else {
            //std::cout<<"getDone (default) "<<id<<": "<<T()<<"\n";
            return T();
        }
    }

    double getNorm(std::string id) {
        //std::cout<<"getting "<<id<<"\n";
        if (p.find(id) != p.end() && p[id] != NULL) {
            //std::cout<<"getDone "<<id<<": "<<*((T *) p[id])<<"\n";
            std::vector<double> valList = this->get< std::vector<double> >(id + ".values");
            std::vector<contention_couple> contList = this->get< std::vector<contention_couple> >(id + ".contention");
            double totalEmp = this->get< double >(id + ".totalEmp");

            if(this->get<double>(id + ".count") == 0)
                return *((double *) p[id]);

            double value = 0;

            for(int i=0; i<valList.size(); i++){
                value += valList[i] * contList[i].emp;
            }

            return value/totalEmp;

        } else {
            //std::cout<<"getDone (default) "<<id<<": "<<T()<<"\n";
            return double();
        }
    }

    template<class T>
    void clear(std::string id) {

        std::vector<T> valNull;
        this->set< std::vector<T> >(id + ".values", valNull);

        std::vector<contention_couple> contNull;
        this->set< std::vector<contention_couple> >(id + ".contention", contNull);

        this->set< double >(id + ".totalEmp", 0);

        this->set< std::string >(id + ".winner", "");
        this->set< double >(id + ".count", 0);
    }



    /** ritorna il puntatore (void*) dell'lelemento cercato
     *
     * @param id
     * @return
     */
    void* pointer(std::string id) {
        //std::cout<<"getting "<<id<<"\n";
        if (p[id] != NULL) {
            //std::cout<<"getDone "<<id<<": "<<*((T *) p[id])<<"\n";
            return p[id];
        } else {
            //std::cout<<"getDone (default) "<<id<<": "<<T()<<"\n";
            return NULL;
        }
    }

    WM_var clone() {
        WM_var newVarMap(this->p);

        return newVarMap;
    }

    /**
     *
     * @param id: chiave della hashMap
     * @param value: valore da inserire (template)
     *
     *  sostituisce l'indirizzo del vecchio valore, allocando
     *  un nuovo puntatore al nuovo valore.
     *      NB. il vecchio puntatore NON viene deallocato.
     */
    template<class T>
    void substitute(std::string id, T value) {
        //std::cout<<"setting "<<id<<": "<< value <<"\n";

        T *point = new T();

        *point = value;
        p[id] = (void*) point;
        //std::cout<<"setDone "<<id<<": "<< *((T*) p[id]) <<"\n";

    }

private:
    /* mappa unica delle variabili*/
    std::map<std::string, void*> p;
};

//nodo della memoria di lavoro

class WM_node {
public:

    WM_node(std::string newInstance, WM_node* instanceFather);
    //nome dello schema
    std::string name;
    //istanza dello schema (ie. nome+parametri)
    std::string instance;
    //releaser: elenco delle variabili della memoria legate in AND
    std::vector<std::string> releaser;
    //contributo degli altri schemi
    std::map<std::string, double *> contribution;
//    //peso del contributo degli schemi
//    std::map<std::string, double *> weight;
    //enfasi del nodo data dalla ltm
    double ltm_emphasis;
    //    //magnitudine (calcolata dalla WM)
    //    double magnitude;
    //    //magnitudine dello schema (acquisita dalla definizione semantica)
    //    double ltMagnitude;
    //    //amplificazione della magnitudine (acquisita dall'esecuzione)
    //    double amplification;
    //    //numero delle volte che si è raggiunto il goal
    double goalCount;
    //ritmo attuale del behaviour (ha solo valore descrittivo)
    double rtm;
    //lenco dei nodi figli
    std::vector< WM_node*> son;
    //puntatore al nodo padre
    WM_node *father;
    //discriminatore dell'astrazione dello schema
    bool abstract;
    //vero se il nodo è stato espanso
    bool expanded;
    //vero se il nodo è goal oriented
    bool teleological;
    //vero se il nodo è da amplificare
    bool amplified;
    //goal: elenco delle variabili della memoria legate in AND
    std::vector<std::string> goal;
    //istanza del comportamento che ha la prelazione sulla comunicazione
//    std::string winner;
//    //vecchia istanza con prelazione
//    std::string oldWinner;
//    //periodo dell'istanza con prelazione
//    double winnerRtm;
//    //magnitudine dell'istanza con prelazione
//    double winnerMag;
    //lista dei contendenti al behaviour (fifo), la testa è il winner
    std::vector<std::string> contenders;
    //valore di dissolvenza, quando arriva a 0 il nodo viene scordato
    double fading;
    //vero se il nodo è bloccato (ie. non puo attivare lo schema motorio)
    bool freezed;
    //vero se il releaser interno del processo associato è vero
    bool internalReleaser;
    //vero se il nodo è in background, quindi non modifica variabili standard
    bool background;

    void loadWeights();

    void saveWeights();

    /** funzione che trasforma un sottoalbero in una lista di nodi
     *
     * @return la lista di tutti i nodi nel sottoalbero radicato
     */
    void setBackground(bool value);

    /** funzione che trasforma un sottoalbero in una lista di nodi
     *
     * @return la lista di tutti i nodi nel sottoalbero radicato
     */
    std::vector<WM_node *> tree2list();

    /** funzione che trasforma un sottoalbero in una lista di nodi
     *
     * @return la lista di tutti i nodi concreti nel sottoalbero radicato
     */
    std::vector<WM_node *> tree2list_concrete();

    /** funzione che trasforma un sottoalbero in una lista di nodi ATTIVI
     *      (ie. rilasciati e non completati)
     *
     * @return la lista di tutti i nodi ATTIVI nel sottoalbero radicato
     *
     *  NOTA: se la radice si trova in un sottoalbero NON attivo, la funzione
     *      restituisce ugualmente la lista dei sottonodi ATTIVI a partire
     *      dalla attuale radice. Per evitare questo si consiglia di utilizzare
     *      isBranchReleased() sulla radice prima di chiamare questa funzione.
     */
    std::vector<WM_node *> activetree2list();

    /** funzione di computo dell'enfasi per l'istanza
     *
     * @param instanceToFind l'istanza del behaviour di cui calcolare la
     *  magnitudine
     * @return l'enfasi totale di tutti i behaviour attivi (rilasciati)
     *  aventi come istanza "instanceToFind"
     */
    double getInstanceEmphasis(std::string instanceToFind);

    //funzione che calocla l'enfasi del singolo nodo (somma pesata di tutti i contributi)
    double emphasis(bool check = true);

    /** funzione di controllo del goal
     *
     * @return TRUE se il goal del nodo è vero
     */
    bool goalStatus();

    /** funzione di controllo del releaser per il singolo nodo
     *
     * @return TRUE se il releaser del nodo è vero
     */
    bool releaserStatus();

    /** funzione per il controllo dei releaser sul ramo
     *
     * @return TRUE se il ramo del nodo ha releaser veri
     *
     * si combina con releaserStatus() e goalStatus() per calcolare il valore dei
     * releaser e dei goal per ogni nodo del ramo di cui quello attuale è
     * foglia
     */
    bool isBranchReleased();

    /**
     * Funzione di controllo del releaser su tutta la memoria
     *
     * @param toFind istanza da cercare
     * @return true se esiste almeno una istanza con releaser vero,
     *          false altrimenti
     */
    bool isReleased(std::string toFind);

    /**
     * amplifica il sottoalbero, maggiorando l'importanza dei nodi con la
     * propria magnitudine
     *
     */
    void amplify(std::string contributingSchema, double factor);

    /**
     * amplifica il sottoalbero, maggiorando l'importanza dei nodi con la
     * propria magnitudine
     *
     */
    void amplify_hierarchical(std::string schemaInstance, double factor);

    /**
     * cerca ed amplifica tutti i nodi che hanno appena raggiunto il goal
     */
    void amplifyNodes();

    /**
     * Scorre l'intera WM e controlla lo stato del fading.
     * Ogni nodo il cui fading è nullo viene rimosso dalla WM
     */
    void forgetNodes();

    //ritorna il primo nodo espandibile del sottoalbero
    WM_node* getExpandableNode();

    //allocazione ed aggiunta di un nuovo figlio
    WM_node* addSon(std::string sonInstance);

    //cerca e restituisci un nodo qualsiasi, che istanzia "name"
    std::vector<WM_node *> getNodesByName(std::string name);

    /** cerca e restituisce tutti i nodi identificati dall'istanza
     *
     * @param name istanza da cercare nella memoria
     * @return lista di tutti i nodi aventi istanza "name"
     */
    std::vector< WM_node*> getNodesByInstance(std::string name);

    /** funzione di controllo della presenza di un behaviour (concreto) sveglio
     *
     * @param name istanza da ricercare
     * @return TRUE se esiste un behaviour "name" già istanziato (sveglio)
     */
    bool isAwake(std::string name);

    //NO MORE USED after seed_learn inclusion
    void updateMagnitude();

    void tic();

    void ticBranch();

    /**
     * controlla se il sottoalbero ha almeno un nodo che esegue
     * delle operazioni
     *
     * @return true se esiste nel sottoalbero almeno un nodo
     *  concreto con releaser vero
     */
    bool isWorking();
};


//taken from seed.cpp

extern WM_var WMV;

extern WM_node *WM;

//FUNZIONI DI SUPPORTO
std::string functor2string(EC_word);

std::vector<std::string> instance2vector(std::string);

void printList(EC_word);

std::vector<std::string> readList(EC_word);

EC_word writeList(std::vector<std::string>);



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



// **** **** **** **** Behaviour **** **** **** **** //


class Behaviour {
public:

    Behaviour();
    //funzione di uscita del behaviour
    virtual void exit() = 0;
    //funzione di ingresso del behaviour
    virtual void start() = 0;
    //schema percettivo del behaviour (ritorna lo stato del releaser interno)
    virtual bool perceptualSchema() = 0;
    //schema motorio del behaviour
    virtual void motorSchema() = 0;

    //update del ritmo (inteso come periodo di attesa)
    void updateRtm(double affordance, double max, double min);
/*
    //funzione di aggiornamento del periodo con legge di weber e soglia
    // il max diventa la soglia oltre il quale lo stimolo viene percepito
    //ATTENZIONE: qui il ritmo non viene integrato con la magnitudine
    void updateRtm_weber2(double newStimulus, double maxStimulus, double minStimulus);

    //funzione di aggiornamento della frequenza con legge di Weber
    //  gli ultimi 2 parametri sono fittizi servono solo per evitare di modificare le chiamate a funzione
    //ATTENZIONE: qui il ritmo non viene integrato con la magnitudine
    void updateRtm_weber(double newStimulus, double fake1, double fake2);
 */

    void setSelfContribution(double c);

    void setContribution(std::string source, std::string target, double c);

    //ritorna il nuovo contributo calcolato
    double addContribution(std::string source, std::string target, double c);

    double getRtm();

    void setDefaultRtm();

    void setRtm(double newRtm);

    void setBehaviourRtm(double newRtm);

    double getEmphasis();

    void setEmphasis(double newEmp);

    //setta il nome del behaviour
    void setName(std::string newName);

    //restituisce il nome del behaviour, compreso di parametri
    std::string getName();

    //setta l'istanza del behaviour (nome+parametri)
    void setInstance(std::string newInstance);

    //restituisce l'istanza del behaviour, compreso di parametri
    std::string getInstance();

    void setReleaser(bool r);

    bool getReleaser();

    double getStimulus();

    double setStimulus(double s);

    bool isUpdated();

    bool isBackground();

    /**
     *
     * @param instances vettore delle istanze da amplificare
     *
     */
    void amplifyAllInstances(std::string source, std::vector<WM_node *> instances);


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

    bool isFreezed();

    /** funzione di settaggio del releaser interno nei nodi della WM
     *
     * @param ir: releaser interno del processo, viene dato in output
     *      dallo schema percettivo.
     *
     * NB. prima di eseguire questa funzione va lockato il semaforo della
     *      WM.
     */
    void setNodeInternalReleaser(bool ir);

    /** funzione per la scrittura del file di debug (PROJ/debug/instance)
     *
     * @param s: stringa da scrivere nel file di debug
     */
    void debug_write(std::string filename ,std::string s);

    /** funzione di controllo del behaviour in WM
     *
     * @return TRUE se il behaviour è presente in WM
     *
     * inoltre, setta il behaviourInstance e behaviourRtm sulla base
     * del nodo eventualmente trovato
     */
    bool perceptWM();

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

} //seed namespace

#endif	/* SEED_H */

