#include "../seed_header.h"
#include <ctype.h>

class WMVBehaviour : public Behaviour{
public:
    // void exit(){
    // }
    void start(){
    }
    std::string getStringType(std::string strVal)
    {
        if(isdigit(strVal[0]) && strVal.find(".") != std::string::npos){
            return "double";
        }else if(isdigit(strVal[0])){
            return "int";
        }else if(strVal=="TRUE" || strVal=="FALSE"){
            return "bool";
        }else
            return "string";
    }
    void cond_loop(){
        if(rate==0)
            //remove(WM->getNodesByInstance(this->getInstance())[0]);
            wmv_set<double>(this->getInstance() + ".done",1);
        else
            setRtm(rate);
    }

protected:
    std::string varname,varvalue,vartype;
    double rate;
};


/*
*   set a WMV to a specific value:
*       set(varName,varValue,rtm=0) 
*           varName: name of the WMV to set
*           varValue: desired value (bool string or double)
*           rtm (optional): period-rate of setting (only once if 0)
*/
class SetBehaviour : public WMVBehaviour{
    public:
    SetBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      varname = instance2vector(instance)[1];
      varvalue = instance2vector(instance)[2];

      if(instance2vector(instance).size()==4)
        rate = atof(instance2vector(instance)[3].c_str());
      else
        rate = 0;

      //guess var type
      vartype = getStringType(varvalue);
      std::cout<<"vartype: "<<vartype<<"\n";
    }

    bool perceptualSchema(){
      return true;
      }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            wmv_set<double>(varname, atof(varvalue.c_str()) );
        } else if(vartype == "int"){
            wmv_set<double>(varname, atoi(varvalue.c_str()) );
        } else if(vartype == "bool"){
            wmv_set<bool>(varname, varvalue=="TRUE"?true:false );
        } else {
            wmv_set<std::string>(varname, varvalue );
        }

        cond_loop();
        pthread_mutex_unlock(&memMutex);
    }
    void exit(){
        //clean the variable
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            wmv_set<double>(varname, 0.0 );
        } else if(vartype == "int"){
            wmv_set<double>(varname, 0 );
        } else if(vartype == "bool"){
            wmv_set<bool>(varname, false );
        } else {
            wmv_set<std::string>(varname, varvalue );
        }
        wmv_set<double>(this->getInstance() + ".done",0);
        pthread_mutex_unlock(&memMutex);
    }
};


/*
*   send a value to a WMV (suffer of contention):
*       set(varName,varValue,rtm)
*           varName: name of the WMV to contend
*           varValue: desired value (bool string or double)
*           rtm: period-rate of sending (only once if 0)
*/
class SendBehaviour : public WMVBehaviour{
    public:
    SendBehaviour(std::string instance){
      setName(instance2vector(instance)[0]);
      setInstance(instance);
      setRtm(QUIESCENCE);

      varowner = instance2vector(instance)[1];
      varname = instance2vector(instance)[2];
      varvalue = instance2vector(instance)[3];

      if(instance2vector(instance).size()==5)
        rate = atof(instance2vector(instance)[4].c_str());
      else
        rate = 0;

      vartype = getStringType(varvalue);
      std::cout<<"vartype: "<<vartype<<"\n";
    }

    bool perceptualSchema(){
      return true;
      }
    void motorSchema(){
        pthread_mutex_lock(&memMutex);
        if(vartype == "double"){
            wmv_compete<double>(varowner, varname, atof(varvalue.c_str()) );
        } else if(vartype == "int"){
            wmv_compete<double>(varowner, varname, atoi(varvalue.c_str()) );
        } else if(vartype == "bool"){
            wmv_compete<bool>(varowner, varname, varvalue=="TRUE"?true:false );
        } else {
            wmv_compete<std::string>(varowner, varname, varvalue );
        }

        cond_loop();
        pthread_mutex_unlock(&memMutex);
    }
    void exit(){
        pthread_mutex_lock(&memMutex);
        wmv_set<double>(this->getInstance() + ".done",0);
        pthread_mutex_unlock(&memMutex);
    }
protected:
    std::string varowner;
};
