//The core of this code is from: 
//	https://www.geeksforgeeks.org/ml-neural-network-implementation-in-c-from-scratch/
//Matrix form of NN can be found in:
//      https://cnl.salk.edu/~schraudo/teach/NNcourse/backprop.html

// NeuralNetwork.hpp 
#include <eigen3/Eigen/Eigen> 
#include <iostream> 
#include <vector> 

#include <fstream>
#include <sstream>
#include <string>

#include <unistd.h>


/*        NETWORK DESCRIPTION   (generic layer)
 *  (i,j) -> (row,col)
 *
 *  1xN     [o o o o o]     y_{l-1} == x_l  (old output / input)
 *  
 *  NxM     [o o o o o]     W_l             (weights)
 *          [o o o o o]
 *          [o o o o o]
 *          [o o o o o]
 *              | |
 *              | |     x_l * W_l
 *              \ /     
 *               V
 *  1xM      [o o o o]      z_l              (network out)
 *              | |
 *              | |     f( z_l )
 *              \ /
 *               V
 *  1xM      [o o o o]      y_l == x_{l+1}   (output / new input)
 */


//machine learning
namespace seed{
namespace ml{

// use typedefs for future ease for changing data types like : float to double 
typedef double Scalar;
//typedef Eigen::MatrixXf Matrix;
typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic> Matrix;
//typedef Eigen::RowVectorXf RowVector;
typedef Eigen::Matrix<double, 1, Eigen::Dynamic> RowVector;
//typedef Eigen::VectorXf ColVector;
typedef Eigen::Matrix<double, Eigen::Dynamic, 1> ColVector;

typedef struct NeuralNetworkStep{
    RowVector input;
    RowVector output;
    RowVector expected_output;
    double error;
    //seed::Time:: //t_point?
} TrainStep;



// ACTIVATION FUNCTIONS and DERIVATIVES
//  see https://en.wikipedia.org/wiki/Activation_function

inline Scalar f_tan(Scalar x) {
    return tanhf(x);
}
inline Scalar df_tan(Scalar x) {
    return 1 - tanhf(x) * tanhf(x);
}

inline Scalar f_ReLU(Scalar x) {
    return ( x > 0.0 ? x : 0.0 );
}
inline Scalar df_ReLU(Scalar x) {
    return ( x > 0.0 ? 1.0 : 0.0 );
}

inline Scalar f_leakyReLU(Scalar x) {
    return ( x >= 0.0 ? x : 0.01*x );
}
inline Scalar df_leakyReLU(Scalar x) {
    return ( x >= 0.0 ? 1.0 : 0.01 );
}

//invention:
inline Scalar f_not_leakyReLU(Scalar x) {
    return ( x <= 0.0 ? x : 0.01*x );
}
inline Scalar df_not_leakyReLU(Scalar x) {
    return ( x <= 0.0 ? 1.0 : 0.01 );
}

inline Scalar f_not_ReLU(Scalar x) {
    return ( x < 0.0 ? x : 0.0 );
}
inline Scalar df_not_ReLU(Scalar x) {
    return ( x < 0.0 ? 1.0 : 0.0 );
}
//--

inline Scalar f_gaussian(Scalar x) {
    return std::pow(M_E, -std::pow( x, 2) );
}
inline Scalar df_gaussian(Scalar x) {
    return -2*x*std::pow(M_E, -std::pow( x, 2) );
}

inline Scalar f_identity(Scalar x) {
    return x;
}
inline Scalar df_identity(Scalar x) {
    return 1.0;
}

// --



//free functions
//Scalar activationFunction(Scalar);
//Scalar activationFunctionDerivative(Scalar);
uint ReadCSV(std::string, std::vector<RowVector*>&);
void DeleteCSV(std::vector<RowVector*>& data);
void genData(std::string, int size = 1000);

inline Scalar sign_func(Scalar x)
{
    if (x > 0)
        return +1.0;
    else if (x == 0)
        return 0.0;
    else
        return -1.0;
};


// neural network implementation class! 
class NeuralNetwork {
public:
    NeuralNetwork();
    
    // constructor 
    NeuralNetwork(std::vector<uint> topology, Scalar learningRate = Scalar(0.005));
    
    // constructor (different activations)
    NeuralNetwork(std::vector<uint> topology, std::vector<std::string> activations, Scalar learningRate = Scalar(0.005));
    
    // constructor (load from file)
    NeuralNetwork(std::string filename, Scalar learningRate = Scalar(0.005));
    
    // Destructor 
    ~NeuralNetwork();
    
    //add the activation to the new layer
    void add_activation(std::string act_type);

    // function for forward propagation of data 
    void propagateForward(RowVector& input);

    // function for backward propagation of errors made by neurons 
    void propagateBackward(RowVector& output);

    // function to calculate errors made by neurons in each layer 
    void calcErrors(RowVector& output);
    
//    //store the errors (mainly for RPROP)
//    void storeErrors();

    // function to update the weights of connections (backpropagation)
    void updateWeights_BP(RowVector& output);
    
    
    // function to update the weights of connections (resilient backpropagation)
    void updateWeights_RPROP(RowVector& output);
    
    // function to update the weights of connections (resilient backpropagation - only sign)
    void updateWeights_RPROP_deep(RowVector& output);

    // function to train the neural network give an array of data points 
    void train(std::vector<RowVector*> input_data, std::vector<RowVector*> output_data);
    
    // function to test the neural network give an array of data points (no learning)
    void test(std::vector<RowVector*> input_data, std::vector<RowVector*> output_data);
    
    //set the parameters and enable the normalization for the network inputs
    void set_input_limits(std::vector<RowVector*> input_data);
    
    //normalize an input data between input_max_limit and input_min_limit
    RowVector normalize_input(RowVector* data);
    
    void save(std::string filename);
    
    

    // storage objects for working of neural network 
    /* 
            use pointers when using std::vector<Class> as std::vector<Class> calls destructor of 
            Class as soon as it is pushed back! when we use pointers it can't do that, besides 
            it also makes our neural network class less heavy!! It would be nice if you can use 
            smart pointers instead of usual ones like this 
     */
    std::vector<RowVector*> neuronLayers; // stores the different layers of out network 
    std::vector<RowVector*> cacheLayers; // stores the unactivated (activation fn not yet applied) values of layers 
    
    std::vector<RowVector*> errors; // errors of the current iteration
    std::vector<RowVector*> errors_old; // errors of the last iteration (used in RPROP) [is it really needed???]
    
    //std::vector<RowVector*> deltas; // update for each neuron
    
    std::vector< std::string > activation_type;
    std::vector< std::pointer_to_unary_function<Scalar,Scalar> > activation_f;
    std::vector< std::pointer_to_unary_function<Scalar,Scalar> > activation_df;
    
    std::vector<Matrix*> deltas_w; // error for each connection
    std::vector<Matrix*> deltas_w_old; // error for each connection of the last iteration
    
    std::vector<Matrix*> weights; // the connection weights itself 
    Scalar learningRate;
    
    std::vector<uint> topology;
    
    RowVector* input_max_limit;
    RowVector* input_min_limit;
    
    //variables/functions to analyze the network
    
    void writeTrace(std::string filename);
    
    double avgLastErrors(int last_n);
    
    std::vector<NeuralNetworkStep> trace;
};

}
}