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
    
    //assign a new value
    template<class T> void assign(std::string in_instance, T in_val){
        //delete the old pointer
        delete (T*)value;
        
        //create a new pointer to the value
        T *point = new T();
        *point = in_val;
        
        //assign the new pointer
        value = (void *) point;
        instance = in_instance;
        time = seed::time::now();
    }
    
    //delete the pointer to the value, calling the destructor of the
    //  specified type T
    //      NOTE: VALUES MUST BE CLEARED AFTER USE!
    template<class T> void clear(){
        delete (T*)value;
        value = NULL;
    }
    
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
class WM_variable {
public:
    WM_variable(){
        
        selected = false;
        set = false;
    }
    
    //delete all the allocated pointers, calling the destructor of the
    //  specified type T
    template<class T> void clear(){
        //erase the winner
        selected_value.clear<T>();
        //erase all proposed values
        for(auto i=0; i<candidate_value.size(); i++)
            candidate_value[i].clear<T>();
    }
    
    //true if a current value have been selected
    bool selected;
    //true if the value have been set directly (bypassing the competition)
    bool set;
    
    seed::time::t_point selection_time;
    WM_value selected_value;
    
    std::vector<WM_value> candidate_value;
};


//HashMap of the working memory variables
class WM_varmap {
public:
    WM_varmap() {
        values_to_remember = SEED_MAX_CONTENTIONS_TO_REMEMBER < 2 ? 2 : SEED_MAX_CONTENTIONS_TO_REMEMBER; //at least two values
        t_start = time::now();
    }

    WM_varmap(std::unordered_map<std::string, std::list< WM_variable > > m) {
        this->v = m;
    }
    
    //
    template<class T>
    void set(std::string instance, std::string id, T value) {
        //std::cout<<"setting "<<id<<": "<< value <<"\n";
        
        //if variable already exists
        if (v.find(id) != v.end()){
            //delete (T*)p.find(id)->second;
            
            //if stored contentions exceed the limits
            if( h[id].size() == values_to_remember ){
                //erase the last stored contention
                h[id].back().clear<T>();
                h[id].pop_back();
            }
            
            //push_front into the list
            h[id].push_front( v[id] );
        }
        
        //set the variable
        v[id].selected = true;
        v[id].set = true;
        v[id].selected_value.assign<T>(instance, value);
        
        //std::cout<<"setDone "<<id<<": "<< *((T*) p[id]) <<"\n";

    }

    template<class T>
    T get(std::string id) {
        if (v.find(id) != v.end() && v[id].selected) {
            return *( (T *) v[id].selected_value.value );
        } else {
            return T();
        }
    }
    
    template<class T>
    T get(std::string id, double seconds_ago) {
        //if the variable exists
        if( v.find(id) != v.end() ){
            //if the current value is the searched one, return it
            if(v[id].selected && time::elapsed(v[id].selection_time, time::now() ) >= seconds_ago)
                return *( (T *) v[id].selected_value.value );
            //oth. search the value into the history
            return *( (T *) search_back_in_time(v[id], seconds_ago).selected_value.value );
        }
        else return T();
    }
    
    template<class T>
    T get(std::string id, time::t_point time_at) {
        
        //if the variable exists
        if( v.find(id) != v.end() ){
            //if the current value is the searched one, return it
            if(v[id].selected && time::elapsed(time_at, v[id].selection_time) <= 0)
                return *( (T *) v[id].selected_value.value );
            //oth. search the value into the history
            return *( (T *) search_back_in_time(v[id], time_at).selected_value.value );
        }
        else return T();
    }

    int history_size(std::string id){
        return h[id].size();
    }
    
    WM_variable history(std::string id, int index){
        int i = 0;
        if(index<h[id].size()){
            for(auto it = h[id].begin(); it != h[id].end(); it++) {
                if(i == index)
                    return *it;
            }
        }
        else
            return WM_variable();
    }
    
    template<class T> void compete(std::string instance, std::string id, T value){
        
        //if variable already exists
        if (v.find(id) != v.end()){
            //if the contention have not been already solved
            if( !v[id].front().selected ){
                
                //search if this instance already proposed a value
                int proposer_index = -1;
                for(auto i=0; i<v[id].front().candidate_value.size(); i++){
                    if( v[id].front().candidate_value[i].instance == instance){
                        proposer_index = i;
                        break;
                    }
                }
                //if the value is the first one proposed by this instance
                if(proposer_index<0){
                    //add a the new value
                    WM_value new_val;
                    new_val.assign<T>(instance,value);
                    v[id].front().candidate_value.push_back(new_val);
                }
                //oth. update the existing value
                else
                    v[id].front().candidate_value[proposer_index].assign<T>(value);
            }
            
        }
        else{
            //create a new value
            WM_value new_val;
            new_val.assign<T>(instance, value);
            
            //create a new variable with this value
            WM_variable new_var;
            new_var.candidate_value.push_back(new_val);
            
            //create new list and push_front the variable
            std::list< WM_variable > n_list;
            n_list.push_front( new_var );
            v[id] = n_list;
        }
    }
    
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
    WM_variable search_back_in_time(std::list< WM_variable > _list, double seconds){
        time::t_point t_current = time::now(); 
        //iterate from the newest element to the oldest one
        for(auto it = _list.begin(); it != _list.end(); it++) {
            //if the elapsed time is 0/negative the value is the most updated
            //  at the instant t_target
            if( time::elapsed(it->selection_time, t_current ) >= seconds )
                //return the TimedValue
                return *it;
        }
        //return null with the oldest time
        return WM_variable();
    }
    
    WM_variable search_back_in_time(std::list< WM_variable > _list, time::t_point t_target){
        //iterate from the newest element to the oldest one
        for(auto it = _list.begin(); it != _list.end(); it++) {
            //if the elapsed time is 0/negative the value is the most updated
            //  at the instant t_target
            if( time::elapsed(t_target, it->selection_time) <= 0 )
                //return the TimedValue
                return *it;
        }
        //return null with the oldest time
        return WM_variable();
    }
    
    /* unique map of variables*/
    std::unordered_map<std::string, WM_variable > v;
    /* history of the variables, storing all past selected/candidate values */
    std::unordered_map<std::string, std::list< WM_variable > > h;
    
    int values_to_remember;
    
    time::t_point t_start;
};


} //seed namespace

#endif	/* WMV_H */

