/*
 * File:   seed_header.h
 * Author: hargalaten
 *
 * Created on 12 dicembre 2012, 15.45
 */

#ifndef LTM_SWI_H
#define	LTM_SWI_H

#include "seed.h"

//#include "eclipseclass.h"

#include <SWI-Prolog.h>
#include <SWI-Stream.h>
#include <SWI-cpp.h>

namespace seed {

//LTM class
class LongTermMemory_eclipseclp : public LongTermMemory {
public:
    
    LongTermMemory_eclipseclp(int &argc, char **argv);
    
    virtual bool loadLTM(std::string);
    
    virtual bool loadNodeSemantics(WM_node *);
    
    virtual bool close();
    
    //WM_node *saveNode(WM_node *);
    
private:
    
//    EC_word writeList(std::vector<std::string>);
//
//    std::vector<std::string> readList(EC_word);
//
//    void printList(EC_word);
//
//    void printSchemaList(EC_word);
//
//    std::string functor2string(EC_word);
//
//    void loadSemantics(EC_word, WM_node*);
//    
//    std::string eclpse_path;
    
    std::string ltm_path;
    
    PlEngine *prolog;
    
};

} //namespace seed


#endif	/* LTM_SWI_H */

