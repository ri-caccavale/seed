/* 
 * File:   learn_header.h
 * Author: hargalaten
 *
 * Created on 17 marzo 2016, 14.58
 */

#ifndef LEARN_HEADER_H
#define	LEARN_HEADER_H

#include "../../seed_header.h"

#define LEARN_COUT 0

#ifdef	__cplusplus
extern "C" {
#endif
    
#define MAX_WEIGHT_VALUE 10.0

/**
 * 
 * @param x variabile
 * @param c massimo bonus [0,1]
 * @param l valore massimo della curva (1 default)
 * @param k steepness, ie. quanto è ripida (-10 default)
 * @param x0 valore medio della sigmoide (0.5 default)
 * 
 * @return bonus/malus da dare al peso [c,c-1]
 * 
 * Funzione logistica (sigmoidea) che restituisce il bonus da dare al peso. 
 */
double learning_logistic( double x, double c, double l=1, double k=-10, double x0=0.5){
    return ( l / ( 1 + std::exp( -k * ( x - x0 ) ) ) ) + ( c - 1 );
}    
    
double learning_step( double x, double c){
    if(x<=c)
        return 1;
    else
        return -1;
} 

void update_weights(std::string effectedInstance, double deErr, std::string left_spacing="\t"){
    double etha=0.01; //etha=0.1;
    //prendi tutte le istanze del nodo che ha partecipato all'ipotesi
    std::vector<WM_node *> effectedNodes = WM->getNodesByInstance(effectedInstance);

    if (effectedNodes.size() != 0) {
        std::map<std::string, double*> weights = wmv_get< std::map<std::string, double*> >(effectedNodes[0]->name + ".weights");

        double contSum = 0;
        //calcola la somma dei contributi
        for (std::map<std::string, double *>::iterator it = effectedNodes[0]->contribution.begin(); it != effectedNodes[0]->contribution.end(); ++it) {
            contSum += *(it->second);
        }

        //per ogni coppia peso-contributo
        for (std::map<std::string, double *>::iterator it = effectedNodes[0]->contribution.begin(); it != effectedNodes[0]->contribution.end(); ++it) {
            std::string sourceName = instance2vector(it->first)[0];
            //calcola la percentuale di contributo di questa istanza
            double pCont = *(it->second); // / contSum;

            double old_w = -1;
            double new_w = -1;

            //applica il learning factor a tutte le istanze del nodo
            double *w = weights[sourceName];
            if (w != NULL) {
                old_w = *w;
                *w = (*w) + etha * deErr * (*(it->second)); // / contSum;
                
                if(*w>=MAX_WEIGHT_VALUE) 
                    *w = MAX_WEIGHT_VALUE;
                else if (*w<=-MAX_WEIGHT_VALUE)
                    *w = -MAX_WEIGHT_VALUE;
                
                new_w = *w;
            }
//            else
//                std::cout<<"ERROR: "<<effectedInstance<<" has no W for "<<sourceName<<"\n";

#if LEARN_COUT
            std::cout << left_spacing <<deErr<<" "<<pCont <<"\n";

            if (old_w - new_w < -0.001)
                std::cout << left_spacing << "\033[0;32m " << it->first << ": " << old_w << "->" << new_w << " \033[0m \n";
            else if (old_w - new_w > 0.001)
                std::cout << left_spacing << "\033[0;31m " << it->first << ": " << old_w << "->" << new_w << " \033[0m \n";
            else
                std::cout << left_spacing << it->first << ": " << old_w << "->" << new_w << " \n";
#endif
        }
        
        wmv_set< std::map<std::string, double*> >(effectedNodes[0]->name + ".weights", weights);
        
        for(int i=0; i<effectedNodes.size(); i++){
            //chiamata ricorsiva per il contributo della gerarchia
            if( effectedNodes[i]->father->abstract && effectedNodes[i]->father->isBranchReleased()){

                //aggiorna il peso di mio padre
                std::string sourceName = effectedNodes[i]->father->name;
                //calcola il contributo del padre
                double fCont = effectedNodes[i]->father->emphasis(false); //WM->getInstanceEmphasis(effectedNodes[i]->father->instance);

                double old_w = -1;
                double new_w = -1;

                //applica il learning factor a tutte le istanze del nodo
                double *w = weights[sourceName];
                if (w != NULL) {
                    old_w = *w;
                    *w = (*w) + etha * deErr * fCont;
                    
                    if(*w>=MAX_WEIGHT_VALUE) 
                        *w = MAX_WEIGHT_VALUE;
                    else if (*w<=-MAX_WEIGHT_VALUE)
                        *w = -MAX_WEIGHT_VALUE;
                    
                    new_w = *w;
                }
//                else
//                    std::cout<<"ERROR: "<<effectedInstance<<" has no W for "<<sourceName<<"\n";

#if LEARN_COUT
                if (old_w - new_w < -0.001)
                    std::cout << left_spacing << "\033[0;32m " << effectedNodes[i]->father->instance << ": " << old_w << "->" << new_w << " \033[0m \n";
                else if (old_w - new_w > 0.001)
                    std::cout << left_spacing << "\033[0;31m " << effectedNodes[i]->father->instance << ": " << old_w << "->" << new_w << " \033[0m \n";
                else
                    std::cout << left_spacing << effectedNodes[i]->father->instance << ": " << old_w << "->" << new_w << " \n";
#endif

                //std::cout<< left_spacing << ">go up<\n";
                update_weights(effectedNodes[0]->father->instance, old_w*deErr, left_spacing + "\t");
            }
            //std::cout<< left_spacing << effectedNodes[i]->father->instance <<" updated!\n";
        }
        
    }
}

void learn(std::string var){
    //discount factor
    //double etha = 0.1;
    double learning_th=0.1;
    
    std::string var_star(var);
    var = "#" + var;
    
    //valore ipotizzato dal sistema
    std::vector<double> valList = wmv_get< std::vector<double> >(var + ".values");
    std::vector<contention_couple> contendersList = wmv_get< std::vector<contention_couple> >(var + ".contention");
    double totalEmp = wmv_get< double >(var + ".totalEmp");
    
    
    std::ofstream file;
    std::string path = "/home/phoenix/catkin_ws/src/seed_learn/src/behaviour/learn/learning/" + var_star;
    file.open(path.c_str(),std::ios::app);
    
    double err_out = std::abs(wmv_get<double>(var_star) - wmv_get<double>(var));
    
    //segna l'errore solo se c'è stata una fase di learning, altrimenti metti errore nullo!
    if(valList.size()!=0)
        file<<err_out<<"\n";
    else
        file<<0<<"\n";
    
    file.close();
    
    //valore ottimo
    double valueStar = wmv_get<double>(var_star);
    double valRange = wmv_get<double>(var_star + ".range");
    
    if(valRange == 0){
        std::cout<<"WARNING: variable "<<var_star<<" has no range! learning aborted\n";
        return;
    }

    double err_out_norm = err_out/valRange;
    
#if LEARN_COUT
    if(valList.size()!=0)
        std::cout<<"learn("<<var<<"): v*: "<< valueStar << " v: " << wmv_get<double>(var) <<" -> "<< err_out <<"\n";
#endif

    //per ogni nodo che ha partecipato alla creazione dell'ipotesi
    for(int i = 0; i<valList.size(); i++){

#if LEARN_COUT
        std::cout<<"cont: "<<contendersList[i].instance<<" ("<< valList[i] <<"|"<<contendersList[i].emp<<")\n";
#endif
        //percentuale d'errore
        double err_node = std::abs(valueStar - valList[i]) / valRange;
        ///aggiorna tutti i pesi
        
        double sigma_err_node=0;
        
        sigma_err_node = learning_logistic(err_node,0.3);
        //sigma_err_node = learning_step(err_node,0.3); //questa è proprio SBAGLIATA, non ha alcun senso matematico
        
#if LEARN_COUT
        std::cout<<"sigma(err_node): "<<sigma_err_node<<"\n";
#endif

        update_weights(contendersList[i].instance, err_out_norm * sigma_err_node);
        
        /*
        //prendi tutte le istanze del nodo che ha partecipato all'ipotesi
        std::vector<WM_node *> hiddens = WM->getNodesByInstance(contList[i].instance);

        if (hiddens.size() != 0) {
            std::map<std::string, double*> weights = wmv_get< std::map<std::string, double*> >(hiddens[0]->name + ".weights");

            double contSum = 0;
            //calcola la somma dei contributi
            for (std::map<std::string, double *>::iterator it = hiddens[0]->contribution.begin(); it != hiddens[0]->contribution.end(); ++it) {
                contSum += *(it->second);
            }

            //per ogni coppia peso-contributo
            for (std::map<std::string, double *>::iterator it = hiddens[0]->contribution.begin(); it != hiddens[0]->contribution.end(); ++it) {
                std::string conName = it->first;
                //calcola la percentuale di contributo di questa istanza
                double pCont = *(it->second); // / contSum;

                double old_w;
                double new_w;

                //applica il learning factor a tutte le istanze del nodo
                double *w = weights[conName];
                if (w != NULL) {
                    old_w = *w;
                    *w = (*w) + etha * err_out_norm * sigma_err_node * (*(it->second)); // / contSum;
                    new_w = *w;
                }
                if (old_w - new_w <= 0)
                    std::cout << "\t \033[0;32m " << conName << ": " << old_w << "->" << new_w << " \033[0m \n";
                else
                    std::cout << "\t \033[0;31m " << conName << ": " << old_w << "->" << new_w << " \033[0m \n";
            }
            wmv_set< std::map<std::string, double*> >(hiddens[0]->name + ".weights", weights);
        }
        */
    }

    if (valList.size() != 0) {
        //std::cout << "\n";
        wmv_clear< double >(var);
    }
     
}




void learn_backprop(std::string var){
    //discount factor
    double etha = 0.025;
    
    std::cout<<"learn("<<var<<"): "<<var<<": "<< wmv_get<double>(var) << " #"<< var << ": " << wmv_get<double>("#" + var) <<"\n";
    
    //valore ottimo
    double valueStar = wmv_get<double>(var);
    
    //valore ipotizzato dal sistema
    var = "#" + var;
    std::vector<double> valList = wmv_get< std::vector<double> >(var + ".values");
    std::vector<contention_couple> contList = wmv_get< std::vector<contention_couple> >(var + ".contention");
    double totalEmp = wmv_get< double >(var + ".totalEmp");
    
    double sum=0;
    for(int i=0; i<valList.size(); i++){
        std::cout<<contList[i].instance<<": "<<valList[i]<<", "<<contList[i].emp<<"\n";
        sum += valList[i] * contList[i].emp;
    }
    double value = sum/totalEmp;
    std::cout<<"val: "<<value<<", "<<sum<<", "<<totalEmp<<"\n";
    
    double dErr = (valueStar - value);
    
    //per ogni nodo che ha partecipato alla creazione dell'ipotesi
    for(int i = 0; i<contList.size(); i++){
        std::cout<<"cont: "<<contList[i].instance<<" ("<< valList[i] <<"|"<<contList[i].emp<<")\n";
        //il learning factor del nodo i è:
        //  lf = dErr * dOut * dEmp
        double dOut = ( valList[i] * totalEmp - sum ) / ( totalEmp*totalEmp );
        ///aggiorna tutti i pesi
        
        //prendi tutte le istanze del nodo che ha partecipato all'ipotesi
        std::vector<WM_node *> hiddens = WM->getNodesByInstance(contList[i].instance);
        
        if (hiddens.size() != 0) {
            //std::cout << "\t" << hiddens[0]->name << ": ";

            std::map<std::string, double*> weights = wmv_get< std::map<std::string, double*> >(hiddens[0]->name + ".weights");
            
            //per ogni coppia peso-contributo
            for (std::map<std::string, double *>::iterator it = hiddens[0]->contribution.begin(); it != hiddens[0]->contribution.end(); ++it) {
                std::string conName = it->first;
                double dEmp = *(it->second);
                
                

                //calcola il learning factor
                double lf = dErr * dOut * dEmp;
                double old_w;
                std::cout<<"lf: "<<lf<<"\n";
                //applica il learning factor a tutte le istanze del nodo
                double *w = weights[conName];
                if (w != NULL) {
                    old_w = *w;
                    if ( *w > etha * lf )
                        *w = (*w) - etha * lf;
                    else
                        *w = 0;
                }
                
                
                std::cout << "\t" << conName << ": "<<old_w<<"->"<<*(weights[conName])<<"\n";
            }
            wmv_set< std::map<std::string, double*> >(hiddens[0]->name + ".weights",weights);
        }
    }
    std::cout<<"\n";   
    
    wmv_clear< double >(var);
     
     
}


#ifdef	__cplusplus
}
#endif

#endif	/* LEARN_HEADER_H */

