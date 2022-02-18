/* 
 * File:   mapping.h
 * Author: hargalaten
 *
 * Created on 26 luglio 2016, 14.31
 */

#ifndef MAPPING_H
#define	MAPPING_H



#ifdef	__cplusplus
extern "C" {
#endif


#include "../../seed_header.h"

#include "opencv2/imgproc/imgproc.hpp"
#include "opencv2/highgui/highgui.hpp"


#define MAP_PX_STEP 80 //pixels
#define MAX_RANGE_MAPPED 9  //meters
#define MAP_SIZE MAX_RANGE_MAPPED*MAP_PX_STEP
#define MAP_YAW_OFFSET -90

#define SCORE_GOAL 60
    
typedef struct map_p {
    double x,y;
    double unc_xy;
    std::string id;
} map_p;

typedef struct anchor_element {
    //cv::RotatedRect rect;
    cv::Vec4d segment;
    double x1,y1;
    double x2,y2;
    int score;
    std::string id;
} acnhor_element;



bool isEqual(const cv::Vec4i& _l1, const cv::Vec4i& _l2)
{
    cv::Vec4i l1(_l1), l2(_l2);

    float length1 = sqrtf((l1[2] - l1[0])*(l1[2] - l1[0]) + (l1[3] - l1[1])*(l1[3] - l1[1]));
    float length2 = sqrtf((l2[2] - l2[0])*(l2[2] - l2[0]) + (l2[3] - l2[1])*(l2[3] - l2[1]));

    float product = (l1[2] - l1[0])*(l2[2] - l2[0]) + (l1[3] - l1[1])*(l2[3] - l2[1]);

    if (fabs(product / (length1 * length2)) < cos(CV_PI / 20))
        return false;

    float mx1 = (l1[0] + l1[2]) * 0.5f;
    float mx2 = (l2[0] + l2[2]) * 0.5f;

    float my1 = (l1[1] + l1[3]) * 0.5f;
    float my2 = (l2[1] + l2[3]) * 0.5f;
    float dist = sqrtf((mx1 - mx2)*(mx1 - mx2) + (my1 - my2)*(my1 - my2));

    if (dist > std::max(length1, length2) * 0.5f)
        return false;

    return true;
}

class MappingBehaviour : public Behaviour{
public:
    MappingBehaviour(std::string instance){
        setName(instance2vector(instance)[0]);
        setInstance(instance);
        setRtm(QUIESCENCE);
        
        nSon = wmv_get<double>("sonar.count");
        
        old_pos_x = wmv_get<double>("engine.x");
        old_pos_y = wmv_get<double>("engine.y");
        old_pos_yaw = wmv_get<double>("engine.yaw");
        
        ego_center.x = MAP_SIZE/2;
        ego_center.y = MAP_SIZE/2;

        //Create a window
        cv::namedWindow("seed_ego_map", 1);
        //cv::namedWindow("src_map", 1);
    }
    bool perceptualSchema(){
        
        //std::vector< map_p > newPoints;
        
        pthread_mutex_lock(&memMutex);
        
        //pos_x = wmv_get<double>("engine.vrep_x");
        //pos_y = wmv_get<double>("engine.vrep_y");
        //pos_yaw = wmv_get<double>("engine.vrep_yaw");

        pos_x = wmv_get<double>("engine.x");
        pos_y = wmv_get<double>("engine.y");
        pos_yaw = wmv_get<double>("engine.yaw");
        
        pthread_mutex_unlock(&memMutex);
        
//        return (pos_x!=old_pos_x && pos_y!=old_pos_y && pos_yaw!=old_pos_yaw);
        return true;
    }
    void motorSchema(){
        
        map_p new_p;
        double dist,scos,ssin,sx,sy,ang;
        std::string name;
        std::stringstream ss;
        
        pthread_mutex_lock(&memMutex);
        //setRtm(0.01);
        setRtm(0.1);



        update_map();
        
        
        //std::cout<<"SONAR:\n";
        for(int i=0; i<nSon; i++){

            ss<<"sonar" << i;

            name = wmv_get<std::string>(ss.str() + ".name");
            dist = wmv_get<double>(ss.str());

            //evita i sonar laterali (fanno schifo in vrep) e i punti troppo distanti (non sono affidabili)
            if( name == "L4" || name == "R4" || dist>4)
                continue;

            ssin = wmv_get<double>(ss.str() + ".sin");
            scos = wmv_get<double>(ss.str() + ".cos");


            ang = wmv_get<double>(ss.str() + ".a");

            //gli angoli vanno compensati rispetto alla direzione dell'oggetto rilevato dal sonar (ang)
            double sang = acos(scos);

            if( i< 4)
                sang = -sang - dtor(ang);
            else
                sang = sang - dtor(ang);

            sx = wmv_get<double>(ss.str() + ".tx");
            sy = wmv_get<double>(ss.str() + ".ty");
            
            //ruota gli angoli di 90gradi in modo che siano in direzione nord sulla mappa
            //scos = -ssin;
            //ssin = scos;
            
            
            //std::cout<<ss.str()<<": "<<sx<<", "<<sy<<"\n";
            
            
//            new_p.x = ego_center.x + sx*MAP_PX_STEP + (dist*MAP_PX_STEP)* scos;
//            new_p.y = ego_center.y + sy*MAP_PX_STEP + (dist*MAP_PX_STEP)* ssin;

            new_p.x = ego_center.x + sx*MAP_PX_STEP + (dist*MAP_PX_STEP)* cos(sang);
            new_p.y = ego_center.y + sy*MAP_PX_STEP + (dist*MAP_PX_STEP)* sin(sang);

            new_p.unc_xy = 0;
            new_p.id = wmv_get<std::string>(ss.str() + ".name");
            
            if(dist<MAX_RANGE_MAPPED && dist!=0){
                map.push_back(new_p);
            }
            
            ss.str("");
        }
        
        pthread_mutex_unlock(&memMutex);
        
        old_pos_x = pos_x;
        old_pos_y = pos_y;
        old_pos_yaw = pos_yaw;
        
        show_map();
    }



    void update_map(){
        
        double dx = pos_x - old_pos_x;
        double dy = pos_y - old_pos_y;
        double dyaw = dtor( pos_yaw - old_pos_yaw );

//        if(std::abs(dx)>0.001 || std::abs(dy)>0.001 || std::abs(dyaw)>0.001){

//            if(std::abs(rtod(dyaw))>15)
//                std::cout << "dx: "<<dx << ", dy: "<<dy << ", dyaw: \033[0;31m"<<rtod(dyaw)<<"\033[0m \n";
//            else
//                std::cout << "dx: "<<dx << ", dy: "<<dy << ", dyaw: "<<rtod(dyaw)<<"\n";
//        }
//        else
//            dx=dy=dyaw=0;

        if(std::abs(dx)<0.001 && std::abs(dy)<0.001 && std::abs(dyaw)<0.001){
            dx=dy=dyaw=0;
        }

        for(int i=0; i<map.size(); i++){

            //TRASFORMA i punti vecchi
            double app_x = (map[i].x - ego_center.x) * std::cos(dyaw) - (map[i].y - ego_center.y) * std::sin(dyaw) - (dx*MAP_PX_STEP*std::cos(dtor(pos_yaw)) + dy*MAP_PX_STEP*std::sin(dtor(pos_yaw)));
            double app_y = (map[i].x - ego_center.x) * std::sin(dyaw) + (map[i].y - ego_center.y) * std::cos(dyaw) - (dx*MAP_PX_STEP*std::sin(dtor(pos_yaw)) - dy*MAP_PX_STEP*std::cos(dtor(pos_yaw)));

            map[i].x = app_x + ego_center.x;
            map[i].y = app_y + ego_center.y;

            map[i].unc_xy = 1;
            //map[i].unc_xy++;
            if(map[i].x<=0 || map[i].x>=MAP_SIZE ||
                    map[i].y<=0 || map[i].y>=MAP_SIZE ||
                    map[i].unc_xy > 100){
                map.erase(map.begin() + i);
                i--;
            }
        }

        for(int i=0; i<anchor.size(); i++){

            //TRASFORMA i punti vecchi
            double app_x = (anchor[i].segment[0] - ego_center.x) * std::cos(dyaw) - (anchor[i].segment[1] - ego_center.y) * std::sin(dyaw) - (dx*MAP_PX_STEP*std::cos(dtor(pos_yaw)) + dy*MAP_PX_STEP*std::sin(dtor(pos_yaw)));
            double app_y = (anchor[i].segment[0] - ego_center.x) * std::sin(dyaw) + (anchor[i].segment[1] - ego_center.y) * std::cos(dyaw) - (dx*MAP_PX_STEP*std::sin(dtor(pos_yaw)) - dy*MAP_PX_STEP*std::cos(dtor(pos_yaw)));

            anchor[i].segment[0] = app_x + ego_center.x;
            anchor[i].segment[1] = app_y + ego_center.y;

            app_x = (anchor[i].segment[2] - ego_center.x) * std::cos(dyaw) - (anchor[i].segment[3] - ego_center.y) * std::sin(dyaw) - (dx*MAP_PX_STEP*std::cos(dtor(pos_yaw)) + dy*MAP_PX_STEP*std::sin(dtor(pos_yaw)));
            app_y = (anchor[i].segment[2] - ego_center.x) * std::sin(dyaw) + (anchor[i].segment[3] - ego_center.y) * std::cos(dyaw) - (dx*MAP_PX_STEP*std::sin(dtor(pos_yaw)) - dy*MAP_PX_STEP*std::cos(dtor(pos_yaw)));

            anchor[i].segment[2] = app_x + ego_center.x;
            anchor[i].segment[3] = app_y + ego_center.y;

//            //TRASFORMA i punti vecchi
//            double app_x = (anchor[i].x1 - ego_center.x) * std::cos(dyaw) - (anchor[i].y1 - ego_center.y) * std::sin(dyaw) - (dx*MAP_PX_STEP*std::cos(dtor(pos_yaw)) + dy*MAP_PX_STEP*std::sin(dtor(pos_yaw)));
//            double app_y = (anchor[i].x1 - ego_center.x) * std::sin(dyaw) + (anchor[i].y1 - ego_center.y) * std::cos(dyaw) - (dx*MAP_PX_STEP*std::sin(dtor(pos_yaw)) - dy*MAP_PX_STEP*std::cos(dtor(pos_yaw)));

//            anchor[i].x1 = app_x + ego_center.x;
//            anchor[i].y1 = app_y + ego_center.y;

//            app_x = (anchor[i].x2 - ego_center.x) * std::cos(dyaw) - (anchor[i].y2 - ego_center.y) * std::sin(dyaw) - (dx*MAP_PX_STEP*std::cos(dtor(pos_yaw)) + dy*MAP_PX_STEP*std::sin(dtor(pos_yaw)));
//            app_y = (anchor[i].x2 - ego_center.x) * std::sin(dyaw) + (anchor[i].y2 - ego_center.y) * std::cos(dyaw) - (dx*MAP_PX_STEP*std::sin(dtor(pos_yaw)) - dy*MAP_PX_STEP*std::cos(dtor(pos_yaw)));

//            anchor[i].x2 = app_x + ego_center.x;
//            anchor[i].y2 = app_y + ego_center.y;

            if(anchor[i].score < SCORE_GOAL)
                anchor[i].score--;

            if(anchor[i].score <= 0){
                anchor.erase(anchor.begin()+i);
                i--;
            }
        }

    }
    void show_map(){
        //stampa l'immagine del cerchio
        mapImg=cv::Mat( MAP_SIZE, MAP_SIZE, CV_8UC3, cv::Scalar(0, 0, 0));
        
        //std::cout<<"MAP: "<<map.size()<<"\n";
        
        for(int i=0; i<map.size(); i++){
            
            if(map[i].unc_xy == 0){
                cv::circle(mapImg, cv::Point(map[i].x, map[i].y), 2 , cv::Scalar(0, 255, 0) , 2, 8, 0);
                cv::putText(mapImg, map[i].id.c_str(), cv::Point(map[i].x, map[i].y), cv::FONT_HERSHEY_SIMPLEX, 1 , cv::Scalar(0, 255, 0) , 2, 8, 0);
            }
            else{
                cv::circle(mapImg, cv::Point(map[i].x, map[i].y), (int) (0.05*map[i].unc_xy) , cv::Scalar(100, 100, 100) , 2, 8, 0);
                cv::circle(mapImg, cv::Point(map[i].x, map[i].y), 2 , cv::Scalar(255, 255, 255) , 2, 8, 0);
            }
        }

        cv::Mat gImg;
        //cv::Canny(mapImg, dst, 50, 200, 3);
        //cvtColor(mapImg, gImg, CV_BGR2GRAY);
        cv::inRange(mapImg, cv::Scalar(250, 250, 250), cv::Scalar(255, 255, 255), gImg);

        cv::Mat element = getStructuringElement( cv::MORPH_RECT,
                                               cv::Size( 3, 3 ));
        /// Apply the erosion operation
        erode( gImg, gImg, element );

        dilate( gImg, gImg, element );
        
        std::vector<cv::Vec4i> lines;
        cv::HoughLinesP(gImg, lines, 1, dtor(1), 80, 30, 50 );

        std::vector<int> labels;
        int numberOfLines = cv::partition(lines, labels, &isEqual);

        std::vector<cv::Vec4d> avg_segment(numberOfLines);
        std::vector<int> sc(numberOfLines);

        for( int i = 0; i < numberOfLines; i++ )
        {
          avg_segment[i]={0,0,0,0};
          sc[i]=0;
        }



        for( size_t i = 0; i < lines.size(); i++ )
        {
          cv::Vec4d l = lines[i];
          //cv::line( gImg, cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), cv::Scalar(255,255,255), 3, CV_AA);
          //cv::line( mapImg, cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), cv::Scalar(0,0,50*labels[i]+1), 3, CV_AA);

          avg_segment[labels[i]]+=l;
          sc[labels[i]]++;
        }

        for( int i = 0; i < numberOfLines; i++ )
        {
          double seg_count = sc[i];
          cv::Vec4d l = avg_segment[i]/seg_count;
          //std::cout<<"VEC-"<<i<<" ["<<sc[i]<<"]: "<<l[0]/sc[i]<<", "<<l[1]/sc[i]<<", "<<l[2]/sc[i]<<", "<<l[3]/sc[i]<<"\n";
          //cv::line( gImg, cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), cv::Scalar(255,255,255), 3, CV_AA);
          //cv::line( mapImg, cv::Point(l[0]/sc[i], l[1]/sc[i]), cv::Point(l[2]/sc[i], l[3]/sc[i]), cv::Scalar(255,0,255), 3, CV_AA);
          anchor_matching(l);
        }

        /// Draw contours + rotated rects + ellipses
        for( int i = 0; i< anchor.size(); i++ )
        {
            if(anchor[i].score>=SCORE_GOAL){
                cv::line( mapImg, cv::Point(anchor[i].segment[0], anchor[i].segment[1]), cv::Point(anchor[i].segment[2], anchor[i].segment[3]), cv::Scalar(0,255,255), 3, cv::LINE_AA);
            }
            else {
                cv::line( mapImg, cv::Point(anchor[i].segment[0], anchor[i].segment[1]), cv::Point(anchor[i].segment[2], anchor[i].segment[3]), cv::Scalar(0,150,150), 3, cv::LINE_AA);
            }
        }

        //disegna il robot
        cv::circle(mapImg, cv::Point(ego_center.x,ego_center.y), 4 , cv::Scalar(255, 255, 0) , 2, 8, 0);
        cv::line(mapImg, cv::Point(ego_center.x,ego_center.y), cv::Point(ego_center.x + 10,ego_center.y), cv::Scalar(255, 255, 0) , 2, 8, 0 );
        cv::rectangle(mapImg, cv::Point(ego_center.x - (0.55*MAP_PX_STEP) ,ego_center.y - (0.35*MAP_PX_STEP) ), cv::Point(ego_center.x + (0.55*MAP_PX_STEP) ,ego_center.y + (0.35*MAP_PX_STEP) ), cv::Scalar(255, 255, 0) , 2, 8, 0);

        //cv::imshow("src_map",gImg);
        //cv::waitKey(3);

        cv::imshow("seed_ego_map",mapImg);
        cv::waitKey(3);
    }
    void start(){
    }
    void exit(){
    }


    //ANCHOR FUNCTIONS
    float euclideanDist(cv::Point2f& p, cv::Point2f& q) {
        cv::Point diff = p - q;
        return cv::sqrt(diff.x*diff.x + diff.y*diff.y);
    }
    bool anchor_matching(cv::Vec4i newSegment){
        int i=0;
        while( i < anchor.size() ){


            if( isEqual(newSegment, anchor[i].segment) )
            {

                cv::Vec4i l1(newSegment);
                cv::Vec4d l2(anchor[i].segment);

                float length_new = sqrtf((l1[2] - l1[0])*(l1[2] - l1[0]) + (l1[3] - l1[1])*(l1[3] - l1[1]));
                float length_seg = sqrtf((l2[2] - l2[0])*(l2[2] - l2[0]) + (l2[3] - l2[1])*(l2[3] - l2[1]));

                if( length_new > length_seg )
                    anchor[i].segment = newSegment;

                if(anchor[i].score < SCORE_GOAL)
                {
                    anchor[i].score+=2;
                }

                return true;
            }
            i++;
        }
        anchor_element app;
        app.segment = newSegment;
        app.score = 10;
        anchor.push_back(app);
        return false;
    }
//    double rect_area(cv::RotatedRect r){
//        return r.size.width * r.size.height;
//    }

private:
    double old_pos_x, old_pos_y, old_pos_yaw;
    double pos_x, pos_y, pos_yaw;
    double nSon;
    std::vector< map_p > map;
    std::vector< anchor_element > anchor;
    map_p ego_center;
    cv::Mat mapImg;
};



#ifdef	__cplusplus
}
#endif

#endif	/* MAPPING_H */

