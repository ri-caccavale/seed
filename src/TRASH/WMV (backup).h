/*
 * File:   seed_header.h
 * Author: hargalaten
 *
 * Created on 12 dicembre 2012, 15.45
 */

#ifndef WMV_H
#define	WMV_H

#include "seed.h"

namespace seed{

//Class containing informations about the value of a variable
class WM_value {
public:
    WM_value(){
        instance = "";
        time = seed::time::now();
        value = NULL;
    }
    
    template<class T> void set(T *in_val){
        delete (T*)value;
        value = in_val;
        time = seed::time::now();
    }
    
    template<class T> void set(std::string in_instance, T *in_val){
        delete (T*)value;
        value = in_val;
        instance = in_instance;
        time = seed::time::now();
    }
    
    template<class T> void set(std::string in_instance, T *in_val, seed::time::t_point in_time){
        delete (T*)value;
        value = in_val;
        instance = in_instance;
        time = in_time;
    }
    
    template<class T> T *get_value(){
        return (T*)value;
    }
    
    std::string get_instance(){
        return instance;
    }
    
    seed::time::t_point get_time(){
        return time;
    }
    
    //delete the pointer to the value, calling the destructor of the
    //  specified type T
    template<class T> void erase(){
        delete (T*)value;
        value = NULL;
    }
    
private:
    //instance of the node proposing this value
    std::string instance; 
    //emphasis value of the node //seed 4.0: emphasis will be computed online to be NEWER. To be removed!
    //double emp;
    //instant of time when this value have been proposed
    seed::time::t_point time;
    //proposed value
    void *value;
};

//Class representing the competition to elect the winning value for a variable
//  among all the proposed values
class WM_contention {
public:
    WM_contention(){
        
        resolved = false;
        directly_set = false;
    }
    WM_contention(void *val){
        winner_value.set<void>("",val);
        
        resolved = false;
        directly_set = false;
    }
    WM_contention(void *val, seed::time::t_point t){
        winner_value.set<void>("",val,t);
        
        resolved = false;
        directly_set = false;
    }
    //set winning value bypassing the competition
    //  -> competition is resolved
    //  -> the variable is directly set
    template<class T> void set_winner_directly(std::string winner_instance, T *val){
        winner_value.set<T>(winner_instance,val);
        
        resolved = true;
        directly_set = true;
        resolution_time = seed::time::now();
    }
    //set winning value by electing a winner among proposed values
    //  -> competition is resolved
    void resolve(int contending_index){
        winner_value = proposed_value[contending_index];
        
        resolved = true;
        resolution_time = seed::time::now();
    }
    //set a custom winning value
    //  -> competition is resolved
    template<class T> void resolve_customly(std::string winner_instance, T *val){
        winner_value.set<T>(winner_instance,val);
        
        resolved = true;
        resolution_time = seed::time::now();
    }
    //add a new proposed value for that variable
    //  proposer_instance: the instance of the node proposing this value
    //  val: proposed value
    template<class T> void propose_value(std::string proposer_instance, T *val){
        //search if this instance already proposed a value
        int proposer_index = -1;
        for(auto i=0; i<proposed_value.size(); i++){
            if( proposed_value[i].get_instance() == proposer_instance){
                proposer_index = i;
                break;
            }
        }
        //if the value is the first one proposed by this instance
        if(proposer_index<0){
            //add a the new value
            WM_value new_val;
            new_val.set(proposer_instance,val);
            proposed_value.push_back(new_val);
        }
        //oth. update the existing value
        else
            proposed_value[proposer_index].set<T>(val);
            
    }
    //get the winner
    //  NOTE: if competition is not resolved, a default value is returned
    WM_value get_winner_value(){
        return winner_value;
    }
    //get the vector of proposed values
    std::vector<WM_value> get_proposed_values(){
        return proposed_value;
    }
    //check if the competition is resolved
    bool is_resolved(){
        return resolved;
    }
    //check if the competition is resolved trivially, i.e. the winner was set
    //  directly, bypassing the competition
    bool is_set(){
        return directly_set;
    }
    //get the instant of time when the competition have been resolved
    seed::time::t_point get_resolution_time(){
        return resolution_time;
    }
    
    //delete all the allocated pointers, calling the destructor of the
    //  specified type T
    template<class T> void erase(){
        //erase the winner
        winner_value.erase<T>();
        //erase all proposed values
        for(auto i=0; i<proposed_value.size(); i++)
            proposed_value[i].erase<T>();
    }
    
    
private:
    bool resolved;
    bool directly_set;
    seed::time::t_point resolution_time;
    WM_value winner_value;
    
    std::vector<WM_value> proposed_value;
};


//HashMap of the working memory variables
class WM_varmap {
public:
    WM_varmap() {
        values_to_remember = SEED_MAX_CONTENTIONS_TO_REMEMBER;
        t_start = time::now();
    }

    WM_varmap(std::unordered_map<std::string, std::list< WM_contention > > m) {
        this->p = m;
    }
    
    //
    template<class T>
    void set(std::string instance, std::string id, T value) {
        //std::cout<<"setting "<<id<<": "<< value <<"\n";

        //create a pointer to the value
        T *point = new T();
        *point = value;
        //create a new contention and solve it directly
        WM_contention new_cont;
        new_cont.set_winner_directly(instance, point);
        
        //if variable already exists
        if (p.find(id) != p.end()){
            //delete (T*)p.find(id)->second;
            
            //if stored contentions exceed the limits
            if( p[id].size() == values_to_remember ){
                //erase the last stored contention
                p[id].back().erase<T>();
                p[id].pop_back();
            }
            
            //push_front into the list
            p[id].push_front( new_cont );
            
        }
        else{
            //create new list and push_front into it!
            std::list< WM_contention > n_list;
            n_list.push_front( new_cont );
            p[id] = n_list;
        }
        //std::cout<<"setDone "<<id<<": "<< *((T*) p[id]) <<"\n";

    }

    template<class T>
    T get(std::string id) {
        if (p.find(id) != p.end() && p[id].front().get_winner().get_value<T>() != NULL) {
            return *( p[id].front().get_winner().get_value<T>() );
        } else {
            return T();
        }
    }
    
    template<class T>
    T get(std::string id, double seconds_ago) {
        if (p.find(id) != p.end() && p[id].front().get_winner().get_value<T>() != NULL) {
            return *( search_back_in_time(p[id], seconds_ago).get_winner().get_value<T>() );
        } else {
            return T();
        }
    }
    
    template<class T>
    T get(std::string id, time::t_point time_at) {
        if (p.find(id) != p.end() && p[id].front().get_winner().get_value<T>() != NULL) {
            return *( search_back_in_time(p[id], time_at).get_winner().get_value<T>() );
        } else {
            return T();
        }
    }

    int history_size(std::string id){
        return p[id].size();
    }
    
    WM_contention history(std::string id, int index_of_contention){
        int i = 0;
        if(index_of_contention<p[id].size()){
            for(auto it = p[id].begin(); it != p[id].end(); it++) {
                if(i == index_of_contention)
                    return *it;
            }
        }
        else
            return WM_contention();
    }
    
    WM_contention contention(std::string id){
        if( p.find(id) != p.end() ) {
            return p[id].front();
        } else {
            return WM_contention();
        }
    }
    
    template<class T> void compete(std::string instance, std::string id, T value){
        //create a pointer to the value
        T *point = new T();
        *point = value;
        
        //if variable already exists
        if (p.find(id) != p.end()){
            //if the contention have been solved
            if( p[id].front().is_resolved() ){
                //create a new contention and shift the old ones (history)
                WM_contention new_cont;
                new_cont.propose_value<T>(instance, point);
                
                //if stored contentions exceed the limits
                if( p[id].size() == values_to_remember ){
                    //erase the last stored contention
                    p[id].back().erase<T>();
                    p[id].pop_back();
                }

                //push_front into the list
                p[id].push_front( new_cont );
            }
            //oth. if contention is still open
            else{
                //propose this value
                p[id].front().propose_value<T>(instance, point);
            }
            
        }
        else{
            //create a new contention and propose this value
            WM_contention new_cont;
            new_cont.propose_value<T>(instance, point);
            //create new list and push_front into it!
            std::list< WM_contention > n_list;
            n_list.push_front( new_cont );
            p[id] = n_list;
        }
    }
    
//    //seed 4.0: never used. To be removed!
//    double getNorm(std::string id) {
//        //std::cout<<"getting "<<id<<"\n";
//        if (p.find(id) != p.end() && p[id].begin().get_winner().value != NULL) {
//            //std::cout<<"getDone "<<id<<": "<<*((T *) p[id])<<"\n";
//            
//            //std::vector<double> valList = this->get< std::vector<double> >(id + ".values");
//            //std::vector<contention_couple> contList = this->get< std::vector<contention_couple> >(id + ".contention");
//            //double totalEmp = this->get< double >(id + ".totalEmp");
//            
//            std::vector<double> valList = this->get< std::vector<double> >(id + ".values");
//
//            if(this->get<double>(id + ".count") == 0)
//                return *((double *) p[id].begin().get_winner().value);
//
//            double value = 0;
//
//            for(int i=0; i<valList.size(); i++){
//                value += valList[i] * contList[i].emp;
//            }
//
//            return value/totalEmp;
//
//        } else {
//            //std::cout<<"getDone (default) "<<id<<": "<<T()<<"\n";
//            return double();
//        }
//    }
//
//    template<class T>
//    void clear_competition(std::string id) {
//
//        std::vector<T> valNull;
//        this->set< std::vector<T> >(id + ".values", valNull);
//
//        std::vector<contention_couple> contNull;
//        this->set< std::vector<contention_couple> >(id + ".contention", contNull);
//
//        this->set< double >(id + ".totalEmp", 0);
//
//        this->set< std::string >(id + ".winner", "");
//        this->set< double >(id + ".count", 0);
//    }
//
//
//
//    /** it returns the pointer (void*) to the searched element
//     *
//     * @param id
//     * @return
//     */
//    void* pointer(std::string id) {
//        //std::cout<<"getting "<<id<<"\n";
//        if (p[id].begin()->get() != NULL) {
//            //std::cout<<"getDone "<<id<<": "<<*((T *) p[id])<<"\n";
//            return p[id].begin()->get();
//        } else {
//            //std::cout<<"getDone (default) "<<id<<": "<<T()<<"\n";
//            return NULL;
//        }
//    }
//
//    WM_varmap clone() {
//        WM_varmap newVarMap(this->p);
//
//        return newVarMap;
//    }
//    
//
//    /**
//     *
//     * @param id: key of the hashMap
//     * @param value: value to insert (template)
//     *
//     *  it substitutes the reference of the old value, allocating
//     *  a new pointer to the new value.
//     *      NOTE: the old reference IS NOT deallocated.
//     */
//    template<class T>
//    void substitute(std::string id, T value) {
//        //std::cout<<"setting "<<id<<": "<< value <<"\n";
//
//        T *point = new T();
//
//        *point = value;
//        p[id].begin()->set( (void*) point );
//        //std::cout<<"setDone "<<id<<": "<< *((T*) p[id]) <<"\n";
//
//    }
    
    
    /**
     *  This function checks if the hashing function of the map is colliding.
     *      NOTE: if there are collisions, it is maybe better to use map (which 
     *            is O(log(n)) on access) instead of unordered_map (which goes
     *            from O(1) without collisions to O(n)).
     */
    bool isColliding(){
        for(size_t bucket = 0; bucket < p.bucket_count(); bucket++) {
            if(p.bucket_size(bucket) > 1) {
                return true;
            }
        }
        return false;
    }

private:
    
    //  NOTE: seconds ago from the current time 
    WM_contention search_back_in_time(std::list< WM_contention > _list, double seconds){
        time::t_point t_current = time::now(); 
        //iterate from the newest element to the oldest one
        for(auto it = _list.begin(); it != _list.end(); it++) {
            //if the elapsed time is 0/negative the value is the most updated
            //  at the instant t_target
            if( it->is_resolved() && time::elapsed(it->get_resolution_time(), t_current ) >= seconds )
                //return the TimedValue
                return *it;
        }
        //return null with the oldest time
        return WM_contention();
    }
    
    WM_contention search_back_in_time(std::list< WM_contention > _list, time::t_point t_target){
        //iterate from the newest element to the oldest one
        for(auto it = _list.begin(); it != _list.end(); it++) {
            //if the elapsed time is 0/negative the value is the most updated
            //  at the instant t_target
            if( it->is_resolved() && time::elapsed(t_target, it->get_resolution_time()) <= 0 )
                //return the TimedValue
                return *it;
        }
        //return null with the oldest time
        return WM_contention();
    }
    
    /* unique map of variables*/
    //std::unordered_map<std::string, void*> p;
    std::unordered_map<std::string, std::list< WM_contention > > p;
    
    int values_to_remember;
    
    time::t_point t_start;
};


} //seed namespace

#endif	/* WMV_H */

