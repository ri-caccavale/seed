/* 
 * File:   mie_Router.h
 * Author: hargalaten
 *
 * Created on 4 febbraio 2013, 13.48
 */

#ifndef MIE_ROUTER_H
#define	MIE_ROUTER_H

#include "../../seed_header.h"

#define LANDMARK_AREA 1

class RoutetoBehaviour : public Behaviour{
public:
    RoutetoBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        goal=instance2vector(instance)[1];
        startLandmark="";
    }
    bool perceptualSchema(){
        
        EC_ref xEclipse,yEclipse,lEclipse,lxEclipse,lyEclipse;
        double xNew,yNew;
        char *s;
        bool rel=false;
        replan=false;
        
        pthread_mutex_lock(&memMutex);
        //acquisisci la posizione attuale
        x=wmv_get<double>("engine.x");
        y=wmv_get<double>("engine.y");
        
        //informa eclipse della posizione attuale
        unify(xEclipse,EC_word(x));
        unify(yEclipse,EC_word(y));
        
        //richiedi il landmark attuale
        post_goal(term(EC_functor("getLandmark",3),xEclipse,yEclipse,lEclipse));
        //richiedi le coordinate esatte del landmark attuale
        post_goal(term(EC_functor("landmark",3),lEclipse,lxEclipse,lyEclipse));
        //esegui
        if(EC_resume()!=EC_succeed)
            std::cout<<"Huston, abbiamo un problema!\n";
        //converti i dati eclipse in c++
        EC_word(lxEclipse).is_double(&xNew);
        EC_word(lyEclipse).is_double(&yNew);
        EC_word(lEclipse).is_string(&s);
        newLandmark=std::string(s);
        //calcola la distanza tra la mia posizione ed il landmark attuale
        ldist=sqrt(((xNew-x)*(xNew-x))+((yNew-y)*(yNew-y)));
        //trova il mio nodo
        me=WM->getNodesByInstance(getInstance())[0];
        //se non ho figli (ie. non sto eseguendo un piano)
        if(me->son.size()==0 || 
                //oppure ho raggiunto il target
                (ldist<LANDMARK_AREA && 
                newLandmark==targetLandmark) ||
                //oppure ho raggiunto un nuovo landmark che non sia ne il target ne lo start
                (newLandmark!=startLandmark && 
                newLandmark!=targetLandmark && 
                ldist<LANDMARK_AREA)){
            //rilascia
            rel=true;
            if(newLandmark!=startLandmark && 
                newLandmark!=targetLandmark && 
                ldist<LANDMARK_AREA)
                replan=true;
            else if(me->son.size()!=0)
                    me->amplify(this->getInstance(),1);
        }

        pthread_mutex_unlock(&memMutex);

        return rel;
    }
    void motorSchema(){
        EC_ref xyFromEclipse,pathFromEclipse,nullFromEclipse;
        EC_ref xToEclipse,yToEclipse,goalToEclipse,pathToEclipse;
        EC_word x_head,tail,y_head,l_head,h_head;
        double xNew,yNew,horizon;
        char *lNew;
        pthread_mutex_lock(&memMutex);
        
        //non amplificare mai
        //me->amplification=0;
        
        if(dead()) return;
        //se ho un figlio
        if(me->son.size()!=0){
            //rimuovilo
            remove(me->son[0]);
            //se ho raggiunto un nuovo landmark
            if(replan){
                //ricalcola la rotta
                startLandmark=newLandmark;
                path.clear();
                //me->amplification=0;
                std::cout<<"REROUTE("<<goal<<")\n";
            }
            //altrimenti ho raggiunto il target
            else
                startLandmark=targetLandmark;
        }
        //altrimenti non ho figli
        else
            startLandmark=newLandmark;
        
        std::stringstream ss;
//        ss<<"planNext("<<x<<","<<y<<","<<goal<<")";
//        post_goal(ss.str().c_str());
//        EC_resume();
//        
//        
//        if(EC_resume(EC_atom("ok"),nullFromEclipse)!= EC_yield)
//            std::cout<<"routeto-no1\n";
//        if(EC_resume(writeList(path),xyFromEclipse)!= EC_yield)
//            std::cout<<"routeto-no2\n";
//        if(EC_resume(EC_atom("ok"),pathFromEclipse)!= EC_yield)
//            std::cout<<"routeto-no3\n";
//        if(EC_resume()==EC_fail)
//            std::cout<<"false\n";
        char *cstr = new char[goal.length() + 1];
        strcpy(cstr, goal.c_str());
        unify(xToEclipse,EC_word(x));
        unify(yToEclipse,EC_word(y));
        unify(goalToEclipse,EC_atom(cstr));
        unify(pathToEclipse,writeList(path));
        post_goal(term(EC_functor("planNext",6),xToEclipse,yToEclipse,goalToEclipse,
                pathToEclipse,xyFromEclipse,pathFromEclipse));
        EC_resume();
        delete [] cstr;
        //printList(pathFromEclipse);
        
        path=readList(EC_word(pathFromEclipse));
        
        EC_word(xyFromEclipse).is_list(x_head,tail);
        x_head.is_double(&xNew);
        tail.is_list(y_head,tail);
        y_head.is_double(&yNew);
        tail.is_list(l_head,tail);
        l_head.is_string(&lNew);
        tail.is_list(h_head,tail);
        h_head.is_double(&horizon);
        targetLandmark=std::string(lNew);
        //EC_resume();
        ss.str("");
        ss<<"goto("<<xNew<<","<<yNew<<")";
        me->addSon(ss.str());
        me->son[0]->contribution=me->contribution;
        
        std::cout<<"route("<<goal<<") from "<<startLandmark<<" to "<<targetLandmark<<" - H"<<horizon<<"\n";
        //printList(path);
           
        setRtm(1);
        pthread_mutex_unlock(&memMutex);
    }
    void start(){}
    void exit(){}
private:
    double x;
    double y;
    double ldist;
    bool replan;
    std::string goal,startLandmark,targetLandmark,newLandmark;
    std::vector<std::string> path;
    WM_node* me;
};

#endif	/* MIE_ROUTER_H */

