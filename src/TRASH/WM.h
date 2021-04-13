/* 
 * File:   seed_header.h
 * Author: hargalaten
 *
 * Created on 12 dicembre 2012, 15.45
 */

#ifndef WM_H
#define	WM_H

#include <iostream>
#include <pthread.h>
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

#include "seed_core.h"


namespace seed{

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
    WM_var();

    WM_var(std::map<std::string, void*> m);

    template<class T>
    void set(std::string id, T value);
    
    template<class T>
    T get(std::string id);
    
    double getNorm(std::string id);
    
    template<class T>
    void clear(std::string id);

    /** ritorna il puntatore (void*) dell'lelemento cercato
     * 
     * @param id
     * @return 
     */
    void* pointer(std::string id);

    WM_var clone();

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
    void substitute(std::string id, T value);
    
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






}

#endif	/* WM_H */

