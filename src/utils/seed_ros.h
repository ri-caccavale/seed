#include <iostream>

#include <tf/transform_broadcaster.h>
#include <tf/transform_listener.h>
#include "geometry_msgs/PoseStamped.h"


namespace seed {

template<class T>
T ros_topic_condwait(T *cond_var, T def_val, double polling_time = 1, std::string plot_msg = ""){
    while(*cond_var == def_val){

        if(plot_msg != "") std::cout<<plot_msg<<std::endl;

        sleep(polling_time);
    }

    T ret = *cond_var;
    *cond_var = def_val;
    return ret;
}

inline void tf_broadcast_pose(tf::TransformBroadcaster broadcaster, geometry_msgs::PoseStamped p, std::string child_frame, std::string parent_frame){

    //std::cout<<"broadcasting: "<<std::endl;
    //std::cout<<p.pose.position<<"---"<<std::endl;
    //std::cout<<p.pose.orientation<<std::endl;

    tf::Transform transform;
    transform.setOrigin(tf::Vector3(p.pose.position.x,p.pose.position.y,p.pose.position.z));
    tf::Quaternion q(p.pose.orientation.x,p.pose.orientation.y,p.pose.orientation.z,p.pose.orientation.w);
    transform.setRotation(q);
    tf::StampedTransform stamp_transform(transform, ros::Time::now(), parent_frame, child_frame);
    broadcaster.sendTransform(stamp_transform);
}

}
