#include "../seed.h"

#include "tf2/exceptions.h"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"

class ExploreBehaviour : public Behaviour{
public:
    ExploreBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();
    
    void motorSchema();

    void start();

    void exit();

protected:

    void update_weights();

    int sample_element();

    // random number generator
    std::mt19937 rnd;

    std::vector<std::string> explorables;
    std::vector<double> weights;

    std::vector<double> w_time;

    int current_target;

    std::string agent;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pb;
};




class PathBehaviour : public Behaviour{
public:
    PathBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::vector<std::string> path;
    int current_target;

    std::string agent;
    WM_node *me;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pb;
};



// ********** CONCRETE PDT BEHAVIORS **********//


class TakePictureBehaviour : public WMVBehaviour{
public:
    TakePictureBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    bool done;

    std::unique_ptr<tf2_ros::Buffer> tf_buffer;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pb_logger;
    //rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pb_all;
};



class WatchToBehaviour : public WMVBehaviour{
public:
    WatchToBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string target_frame;
    std::string command;
    std::string topic;
    std::string contended_variable;

    std::unique_ptr<tf2_ros::Buffer> tf_buffer;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};


class FlyToBehaviour : public WMVBehaviour{
public:
    FlyToBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string target_frame;
    std::string command;
    std::string topic;
    std::string contended_variable;

    std::unique_ptr<tf2_ros::Buffer> tf_buffer;

    //rclcpp::Node::SharedPtr nh;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};


class GoToBehaviour : public WMVBehaviour{
public:
    GoToBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string target_frame;
    std::string command;
    std::string topic;
    std::string contended_variable;

    std::unique_ptr<tf2_ros::Buffer> tf_buffer;

    //rclcpp::Node::SharedPtr nh;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};



class FollowBehaviour : public WMVBehaviour{
public:
    FollowBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string target_frame;
    std::string command;
    std::string topic;
    std::string contended_variable;

    std::unique_ptr<tf2_ros::Buffer> tf_buffer;

    //rclcpp::Node::SharedPtr nh;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};


class TakeOffBehaviour : public WMVBehaviour{
public:
    TakeOffBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string command;
    std::string topic;
    std::string contended_variable;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};


class LandBehaviour : public WMVBehaviour{
public:
    LandBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string command;
    std::string topic;
    std::string contended_variable;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};


class WaitBehaviour : public WMVBehaviour{
public:
    WaitBehaviour(std::string instance);

    static Behavior *create(std::string instance);

    bool perceptualSchema();

    void motorSchema();

    void start();

    void exit();

protected:
    std::string command;
    std::string topic;
    std::string contended_variable;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pbs;
};