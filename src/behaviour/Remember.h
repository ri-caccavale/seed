/* 
 * File:   mie_Remember.h
 * Author: hargalaten
 *
 * Created on 16 dicembre 2012, 14.36
 */

#ifndef MIE_REMEMBER_H
#define	MIE_REMEMBER_H

#include "../seed_header.h"

class RememberBehaviour : public Behaviour{
public:
    RememberBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);

        std::vector<std::string> iv = instance2vector(this->getInstance());

        instance_to_remember = iv[1];

        if(iv.size()>2)
            parent_of_instance = iv[2];
        else
            parent_of_instance = "alive"; // add the node to alive by default

    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        
        pthread_mutex_lock(&memMutex);
        //se la WM è stata deallocata esci
        if(WM==NULL){
            pthread_mutex_unlock(&memMutex);
            return;
        }
        //se l'instanza da ricordare non è presente nella WM
        std::vector<WM_node *> r_nodes = WM->getNodesByInstance(instance_to_remember);
        std::vector<WM_node *> p_nodes = WM->getNodesByInstance(parent_of_instance);
        if(r_nodes.size() == 0 && p_nodes.size() != 0)
            //aggiungi il nuovo nodo alla WM
            p_nodes[0]->addSon(instance_to_remember);
        //rimuovi il mio nodo dalla WM
        //remove((WM->getNodesByInstance(this->getInstance()))[0]);
        wmv_set<double>(parent_of_instance + ".remember." + instance_to_remember, 1.0);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){};
    void exit(){
        // clear WMVs
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(parent_of_instance + ".remember." + instance_to_remember, 0.0);
        pthread_mutex_unlock(&memMutex);

    };
private:
    std::string instance_to_remember;
    std::string parent_of_instance;
};


#endif	/* MIE_REMEMBER_H */

