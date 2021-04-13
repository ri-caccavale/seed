/* 
 * File:   show.h
 * Author: hargalaten
 *
 * Created on 17 aprile 2015, 10.46
 */

#ifndef SHOW_H
#define	SHOW_H

#include "../seed_header.h"
#include <graphviz/gvc.h>

#include <image_transport/image_transport.h>
#include <cv_bridge/cv_bridge.h>

// set to 1/0 to turn on/off the image visualization with opencv window
#define SHOW_OPENCV_IMAGE 0


class ShowBehaviour : public Behaviour{
public:
    ShowBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        char * args[] = {
            "dot",
            "-Tpng", /*gif output*/
            "-Oabc1.png" /*output to file abc.gif*/
        };
        
        //prendi la lista dei nodi da visualizzare
        targetNodes=WM->getNodesByInstance(instance2vector(instance)[1]);
        
        /* set up a graphviz context */
        gvc = gvContext();
        
        /* parse command line args - minimally argv[0] sets layout engine */
        gvParseArgs(gvc, sizeof(args)/sizeof(char*), args);
        
        //eable ros image-stream
        image_transport::ImageTransport it(nh);
        image_pub = it.advertise("image_show", 1);
        
        this->setContribution("fake","avoid",0.5);
        
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        
        bool targetNotAlive=false;
        /* Create a simple digraph */
        graph = agopen("g", Agdirected,0);
        
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //controlla che non sia stato deallocato durante l'attesa al semaforo
        std::vector<WM_node*> meVec = WM->getNodesByInstance(this->getInstance());
        if (meVec.size() == 0) {
            std::cout << this->getInstance() << " (ms) DEALLOCATED\n";
            pthread_mutex_unlock(&memMutex);
            return;
        }
        WM_node* me = meVec[0];
        
        //non amplificare questo processo
        //me->amplification=0;
        
        //setRtm(0.1);
        Agnode_t * alive;
        //se il nodo target non è ALIVE
        if(targetNodes.size()!=0 && targetNodes[0]!=WM){
            targetNotAlive=true;
            //alloca un agNode alive da visualizzare
            alive=wmNode2agNode(WM);
        }
        //per ogni nodo dell'istanza da visualizzare
        for (int i = 0; i < targetNodes.size(); i++) {
            //crea un agNode root come radice del sottoalbero
            Agnode_t *root = wmNode2agNode(targetNodes[i]);
            //se il target è alive
            if(targetNotAlive){
                //aggiungi un edge da alive alla radice del sottoalbero
                Agedge_t *e = agedge(graph, alive, root, 0, 1);
                //setta l'edge come tratteggiato
                agsafeset(e,"style","dashed","");
            }
            //visualizza ricorsivamente il sottoalbero
            wm2graph(targetNodes[i], root);
        }
        pthread_mutex_unlock(&memMutex);
        
        /* Compute a layout using layout engine from command line args */
        gvLayoutJobs(gvc, graph);
        /* Write the graph according to -T and -o options */
        gvRenderJobs(gvc, graph);
        /* Free layout data */
        gvFreeLayout(gvc, graph);
        /* Free graph structures */
        agclose(graph);
        
        cv::Mat graphImg;
        //leggi il png generato da graphviz
        graphImg=cv::imread("noname.gv.png",CV_LOAD_IMAGE_COLOR);
        if (!graphImg.data) // Check for invalid input
        {
            std::cout << "Could not open or find the image" << std::endl;
            return;
        }

        //publish image
        sensor_msgs::ImagePtr msg = cv_bridge::CvImage(std_msgs::Header(), "bgr8", graphImg).toImageMsg();
        image_pub.publish(msg);

#if SHOW_OPENCV_IMAGE
        cv::imshow(this->getInstance(), graphImg); // Show our image inside it.
        cv::waitKey(3);
#endif
        
    }
    void wm2graph(WM_node *node, Agnode_t *f){
        //std::cout<<node->instance<<"\n";
        
        //per ogni nodo figlio
        for(int i=0; i<node->son.size(); i++){
            //se il nodo è stato espanso
            if (node->son[i]->expanded) {
                //crea un agNode che rappresenta il nodo attuale
                Agnode_t *n = wmNode2agNode(node->son[i]);
                //aggiungi un edge che lega il padre al nuovo nodo figlio
                Agedge_t *e = agedge(graph, f, n, 0, 1);
                
                //stampa gli elementi del releaser sull'arco
                showReleaserOnEdge(e,node->son[i]);
                
                //stampa il sottoalbero radicato nel figlio
                wm2graph(node->son[i], n);
            }
        }
        
    }
    Agnode_t *wmNode2agNode(WM_node* node){
        std::stringstream ss;
        
        if(node->background)
            ss<<"#";
        
        //crea una stringa con nome e ritmo
        ss << node->instance << "\n" 
                //<< (node->rtm < 0.0001 ? 0.0 : node->rtm) << " "
                << "(" << WM->getInstanceEmphasis(node->instance) << ")"; 
        
        std::string str = ss.str();
        //trasforma la stringa in char*
        char * writable = new char[str.size() + 1];
        std::copy(str.begin(), str.end(), writable);
        writable[str.size()] = '\0';
        
        //crea un nuovo agNode
        
        Agnode_t *n = agnode(graph, writable, 1);
        
        showContributions(n,node);
        
        delete[] writable;
        agsafeset(n, "penwidth", "2.0", "");
        if(node->abstract)
            agsafeset(n, "style", "dashed", "");
        
        //se il goal e risolto
        if(node->goalStatus())
            //setta il colore del nodo a blu
            agsafeset(n, "color", "blue", "");
        //se il nodo è attivo (ie. non quiescente e rilasciato)
        else if (node->rtm != QUIESCENCE && WM->isReleased(node->instance)) { //node->son[i]->isBranchReleased() ){
            //setta il colore del nodo a verde
            agsafeset(n, "color", "green", "");
        } //altrimenti
        else //se il colore del nodo non è verde (ie. non ho già disegnato altre istanze rilasciate)
            if (agget(n, "color") != "green")
                //setta il colore del nodo a rosso
                agsafeset(n, "color", "red", "");
        
        //ritorna il nodo creato
        return n;
    }
    
    void showContributions(Agnode_t *n, WM_node *node){
        
        std::stringstream ss;
        bool first = true;
        
        for (std::map<std::string, double *>::iterator it = node->contribution.begin(); it != node->contribution.end(); ++it) {
            
            if(it->second == NULL)
                continue;
            
            double *w = wmv_get< std::map<std::string, double*> >(node->name + ".weights")[it->first];
            
            if(w == NULL)
                continue;
            
            if(first)
                first = false;
            else
                ss<<"\n";
            
            ss<<it->first<<": "<<*(it->second)<<"x"<< *w;
            
        }
        
        if(!first){
            std::string str = ss.str();
            //trasforma la stringa in char*
            char * writable = new char[str.size() + 1];
            std::copy(str.begin(), str.end(), writable);
            writable[str.size()] = '\0';
            //crea un nuovo agNode
            Agnode_t *n_cont = agnode(graph, writable, 1);
            delete[] writable;

            agsafeset(n_cont, "shape", "box", "");

            agsafeset(n_cont, "fontsize", "10", "");
            agsafeset(n_cont, "height", "0.25", "");

            Agedge_t *e = agedge(graph, n_cont, n, 0, 1);
        }
        
    }
    
    void showReleaserOnEdge(Agedge_t *e, WM_node *node){
        bool nodeReleased = true;
        std::stringstream ss;
        for(int i=0; i<node->releaser.size(); i++){
            if(node->releaser[i].at(0) != '-' && wmv_get<double>(node->releaser[i]) != 1){
                nodeReleased = false;
                //ss<<"~";
                ss<<"<font color=\"red\">"<<node->releaser[i]<<"</font>";
            }
            else
                ss<<"<font color=\"green\">"<<node->releaser[i]<<"</font>";

            if(i != node->releaser.size()-1)
                //ss<<"\n";
                ss<<"<br />";
        }

        std::string str = ss.str();
        //trasforma la stringa in char*
        char * writable = new char[str.size() + 1];
        std::copy(str.begin(), str.end(), writable);
        writable[str.size()] = '\0';
        
        char *lab = agstrdup_html(agroot(e),writable);

        //agsafeset(e,"label",writable,"");
        agsafeset(e,"label",lab,""); //html-like string
        delete[] writable;
        
        //string must be removed!!
        agstrfree(agroot(e),lab);
        
        

//        ss.str("");
//        //mostra il peso dell'arco
//        double * w = wmv_get< std::map<std::string, double*> >(n->name + ".weights")[ n->father->name ];
//            //double * c = node->son[i]->contribution[node->instance];
//            if(w!=NULL) //&& c!=NULL)
//                ss<<""<<*w<<"  ";
//            else
//                ss<<"";
//        
//        str = ss.str();
//        //trasforma la stringa in char*
//        writable = new char[str.size() + 1];
//        std::copy(str.begin(), str.end(), writable);
//        writable[str.size()] = '\0';
//
//        agsafeset(e,"headlabel",writable,"");
//        delete[] writable;
        
        if(nodeReleased)
            agsafeset(e,"color","green",""); //agsafeset(e,"fontcolor","green","");
        else
            agsafeset(e,"color","red",""); //agsafeset(e,"fontcolor","red","");
    }

    void start() {

    }
    void exit(){
        //libera il contesto del graph
        gvFreeContext(gvc);
#if SHOW_OPENCV_IMAGE
        // chiudi la finestra
        cv::destroyWindow(this->getInstance());
        cv::waitKey(1);
#endif
    }
protected:
    GVC_t *gvc;
    Agraph_t *graph;
    std::vector< WM_node * > targetNodes;
    
    ros::NodeHandle nh;
    image_transport::Publisher image_pub;
};



class ShowLessBehaviour : public Behaviour{
public:
    ShowLessBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        char * args[] = {
            "dot",
            "-Tpng", /*gif output*/
            "-Oabc1.png" /*output to file abc.gif*/
        };
        
        //prendi la lista dei nodi da visualizzare
        targetNodes=WM->getNodesByInstance(instance2vector(instance)[1]);
        
        /* set up a graphviz context */
        gvc = gvContext();
        
        /* parse command line args - minimally argv[0] sets layout engine */
        gvParseArgs(gvc, sizeof(args)/sizeof(char*), args);
        
        //eable ros image-stream
        image_transport::ImageTransport it(nh);
        image_pub = it.advertise("image_show", 1);
        
    }
    bool perceptualSchema(){
        return true;
    }
    void motorSchema(){
        
        bool targetNotAlive=false;
        /* Create a simple digraph */
        graph = agopen("g", Agdirected,0);
        
        pthread_mutex_lock(&memMutex);
        if(dead())
            return;
        //controlla che non sia stato deallocato durante l'attesa al semaforo
        std::vector<WM_node*> meVec = WM->getNodesByInstance(this->getInstance());
        if (meVec.size() == 0) {
            std::cout << this->getInstance() << " (ms) DEALLOCATED\n";
            pthread_mutex_unlock(&memMutex);
            return;
        }
        WM_node* me = meVec[0];
        
        //non amplificare questo processo
        //me->amplification=0;
        
        //setRtm(0.1);
        Agnode_t * alive;
        //se il nodo target non è ALIVE
        if(targetNodes.size()!=0 && targetNodes[0]!=WM){
            targetNotAlive=true;
            //alloca un agNode alive da visualizzare
            alive=wmNode2agNode(WM);
        }
        //per ogni nodo dell'istanza da visualizzare
        for (int i = 0; i < targetNodes.size(); i++) {
            //crea un agNode root come radice del sottoalbero
            Agnode_t *root = wmNode2agNode(targetNodes[i]);
            //se il target è alive
            if(targetNotAlive){
                //aggiungi un edge da alive alla radice del sottoalbero
                Agedge_t *e = agedge(graph, alive, root, 0, 1);
                //setta l'edge come tratteggiato
                agsafeset(e,"style","dashed","");
            }
            //visualizza ricorsivamente il sottoalbero
            wm2graph(targetNodes[i], root);
        }
        pthread_mutex_unlock(&memMutex);
        
        /* Compute a layout using layout engine from command line args */
        gvLayoutJobs(gvc, graph);
        /* Write the graph according to -T and -o options */
        gvRenderJobs(gvc, graph);
        /* Free layout data */
        gvFreeLayout(gvc, graph);
        /* Free graph structures */
        agclose(graph);
        
        cv::Mat graphImg;
        //leggi il png generato da graphviz
        graphImg=cv::imread("noname.gv.png",CV_LOAD_IMAGE_COLOR);
        if (!graphImg.data) // Check for invalid input
        {
            std::cout << "Could not open or find the image" << std::endl;
            return;
        }
        
        //publish image
        sensor_msgs::ImagePtr msg = cv_bridge::CvImage(std_msgs::Header(), "bgr8", graphImg).toImageMsg();
        image_pub.publish(msg);

#if SHOW_OPENCV_IMAGE
        cv::imshow(this->getInstance(), graphImg); // Show our image inside it.
        cv::waitKey(3);
#endif 
        
    }
    void wm2graph(WM_node *node, Agnode_t *f){
        //std::cout<<node->instance<<"\n";
        
        //per ogni nodo figlio
        for(int i=0; i<node->son.size(); i++){
            //se il nodo è stato espanso
            if (node->son[i]->expanded && node->son[i]->releaserStatus()) {
                //crea un agNode che rappresenta il nodo attuale
                Agnode_t *n = wmNode2agNode(node->son[i]);
                //aggiungi un edge che lega il padre al nuovo nodo figlio
                Agedge_t *e = agedge(graph, f, n, 0, 1);
                
                //stampa gli elementi del releaser sull'arco
                showReleaserOnEdge(e,node->son[i]);
                
                //stampa il sottoalbero radicato nel figlio
                wm2graph(node->son[i], n);
            }
        }
        
    }
    Agnode_t *wmNode2agNode(WM_node* node){
        std::stringstream ss;
        
        if(node->background)
            ss<<"#";
        
        //crea una stringa con nome e ritmo
        ss << node->instance << "\n" 
                //<< (node->rtm < 0.0001 ? 0.0 : node->rtm) << " "
                << "(" << WM->getInstanceEmphasis(node->instance) << ")"; 
        
        std::string str = ss.str();
        //trasforma la stringa in char*
        char * writable = new char[str.size() + 1];
        std::copy(str.begin(), str.end(), writable);
        writable[str.size()] = '\0';
        //crea un nuovo agNode
        Agnode_t *n = agnode(graph, writable, 1);
        delete[] writable;
        agsafeset(n, "penwidth", "2.0", "");
        if(node->abstract)
            agsafeset(n, "style", "dashed", "");
        
        //se il nodo è attivo (ie. non quiescente e rilasciato)
        if (node->rtm != QUIESCENCE && WM->isReleased(node->instance)) { //node->son[i]->isBranchReleased() ){
            //setta il colore del nodo a verde
            agsafeset(n, "color", "green", "");
        } //altrimenti
        else //se il colore del nodo non è verde (ie. non ho già disegnato altre istanze rilasciate)
            if (agget(n, "color") != "green")
                //setta il colore del nodo a rosso
                agsafeset(n, "color", "red", "");
        
        //ritorna il nodo creato
        return n;
    }
    
    void showReleaserOnEdge(Agedge_t *e, WM_node *n){
        bool nodeReleased = true;
        std::stringstream ss;
        for(int i=0; i<n->releaser.size(); i++){
            if(n->releaser[i].at(0) != '-' && wmv_get<double>(n->releaser[i]) != 1){
                nodeReleased = false;
                //ss<<"~";
            }
                ss<<n->releaser[i];

            if(i != n->releaser.size()-1)
                ss<<"\n";
        }

        std::string str = ss.str();
        //trasforma la stringa in char*
        char * writable = new char[str.size() + 1];
        std::copy(str.begin(), str.end(), writable);
        writable[str.size()] = '\0';

        agsafeset(e,"label",writable,"");
        delete[] writable;

        if(nodeReleased)
            agsafeset(e,"fontcolor","green","");
        else
            agsafeset(e,"fontcolor","red","");
    }

    void start() {

    }
    void exit(){
        //libera il contesto del graph
        gvFreeContext(gvc);
#if SHOW_OPENCV_IMAGE
        // chiudi la finestra
        cv::destroyWindow(this->getInstance());
        cv::waitKey(1);
#endif
    }
protected:
    GVC_t *gvc;
    Agraph_t *graph;
    std::vector< WM_node * > targetNodes;
    
    ros::NodeHandle nh;
    image_transport::Publisher image_pub;
};

#endif	/* SHOW_H */

