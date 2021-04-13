#include "seed_nn.h"

#include "../seed_geometry.h"
#include "../seed_debug.h"

namespace seed{
namespace ml{
    
NeuralNetwork::NeuralNetwork() {
}

// constructor of neural network class 
NeuralNetwork::NeuralNetwork(std::vector<uint> topology, Scalar learningRate) {
    this->topology = topology;
    
    this->learningRate = learningRate;
    for (uint i = 0; i < topology.size(); i++) {
        
        neuronLayers.push_back(new RowVector(topology[i]));
        cacheLayers.push_back(new RowVector(topology[i]));
        //deltas.push_back(new RowVector(topology[i]));

        
        errors.push_back(new RowVector(topology[i]));
        errors_old.push_back(new RowVector(topology[i]));
        errors.back()->setConstant(0.0);
        errors_old.back()->setConstant(0.0);
        
        //set activation
        add_activation( "tanh" ); //default
        
        // initialze weights matrix 
        if (i > 0) {
            weights.push_back(new Matrix(topology[i - 1], topology[i]));
            weights.back()->setRandom();
            
            deltas_w.push_back(new Matrix(topology[i - 1], topology[i]));
            deltas_w.back()->setConstant(learningRate); //default
            
            deltas_w_old.push_back(new Matrix(topology[i - 1], topology[i]));
            deltas_w_old.back()->setConstant(learningRate); //default
        }
    }
    
    input_max_limit = NULL;
    input_min_limit = NULL;
};


NeuralNetwork::NeuralNetwork(std::vector<uint> topology, std::vector<std::string> activations, Scalar learningRate) {
    this->topology = topology;
    
    this->learningRate = learningRate;
    for (uint i = 0; i < topology.size(); i++) {
        
        neuronLayers.push_back(new RowVector(topology[i]));
        cacheLayers.push_back(new RowVector(topology[i]));
        //deltas.push_back(new RowVector(topology[i]));

        
        errors.push_back(new RowVector(topology[i]));
        errors_old.push_back(new RowVector(topology[i]));
        errors.back()->setConstant(0.0);
        errors_old.back()->setConstant(0.0);
        
        //set activation
        add_activation( activations[i] );
        
        // initialze weights matrix 
        if (i > 0) {
            weights.push_back(new Matrix(topology[i - 1], topology[i]));
            weights.back()->setRandom();
            
            deltas_w.push_back(new Matrix(topology[i - 1], topology[i]));
            deltas_w.back()->setConstant(learningRate); //default
            
            deltas_w_old.push_back(new Matrix(topology[i - 1], topology[i]));
            deltas_w_old.back()->setConstant(learningRate); //default
        }
    }
    
    input_max_limit = NULL;
    input_min_limit = NULL;
};


NeuralNetwork::NeuralNetwork(std::string filename, Scalar learningRate) {
    std::ifstream file(filename);
    
    // read the file 
    if (file.is_open()) {

        uint r=0;
        uint c=0;
        uint w=0;
        
        this->learningRate = learningRate;
        
        std::string line, column, word;
        // determine number of columns in file 
        getline(file, line, '\n');

        //std::replace(line.begin(), line.end(), ',', ';');
        std::replace(line.begin(), line.end(), '.', ','); //IF stof works with commas

        std::stringstream ss(line);
        std::vector<Scalar> parsed_vec;
        while (std::getline(ss, word, ' ')) {
            this->topology.push_back( std::stof(&word[0]) );
        }

        
        for (uint i = 0; i < topology.size(); i++) {
        
            neuronLayers.push_back(new RowVector(topology[i]));
            cacheLayers.push_back(new RowVector(topology[i]));
            //deltas.push_back(new RowVector(topology[i]));


            errors.push_back(new RowVector(topology[i]));
            errors_old.push_back(new RowVector(topology[i]));
            errors.back()->setConstant(0.0);
            errors_old.back()->setConstant(0.0);

            // initialze weights matrix 
            if (i > 0) {
                weights.push_back(new Matrix(topology[i - 1], topology[i]));

                deltas_w.push_back(new Matrix(topology[i - 1], topology[i]));
                deltas_w.back()->setConstant(learningRate); //default
                
                deltas_w_old.push_back(new Matrix(topology[i - 1], topology[i]));
                deltas_w_old.back()->setConstant(learningRate); //default
            }
        }
        
        
        
        while( getline(file, line, '\n') ){
            
            //std::replace(line.begin(), line.end(), ',', ';');
            std::replace(line.begin(), line.end(), '.', ','); //IF stof works with commas
            
            c=0;
            
            std::stringstream ss(line);
            while (std::getline(ss, column, ';')) {
                
                r=0;
                
                std::stringstream ssc(column);
                
                while (std::getline(ssc, word, ' ')) {
                    //std::cout<<"loading: "<<word<<std::endl;
                    
                    weights[w]->coeffRef(r, c) = Scalar(std::stof(&word[0]));
                    
                    r++;
                }
                
                c++;
            }
            
            w++;
        }
        
    }
    
    input_max_limit = NULL;
    input_min_limit = NULL;
    
    file.close();
}

// destructor of neural network class 
NeuralNetwork::~NeuralNetwork() {
    
    for (uint i = 0; i < topology.size(); i++) {
        delete neuronLayers[i];
        delete cacheLayers[i];
        //delete deltas[i];
        
        delete errors[i];
        delete errors_old[i];
        if(i>0){
            //delete weights[i-1];
            //delete deltas_w[i-1];
            delete weights[i-1];
            delete deltas_w[i-1];
            delete deltas_w_old[i-1];
        }
    }
    
    neuronLayers.clear();
    cacheLayers.clear();
    //deltas.clear();
    deltas_w.clear();
    deltas_w_old.clear();
    errors.clear();
    errors_old.clear();
    weights.clear();
    
    delete input_max_limit;
    delete input_min_limit;
};

void NeuralNetwork::add_activation(std::string act_type) {
    //set activation
        if( act_type ==  "tanh" ){
            activation_type.push_back("tanh");
            activation_f.push_back(std::ptr_fun(f_tan));
            activation_df.push_back(std::ptr_fun(df_tan));
        }
        else if( act_type ==  "ReLU" ){
            activation_type.push_back("ReLU");
            activation_f.push_back(std::ptr_fun(f_ReLU));
            activation_df.push_back(std::ptr_fun(df_ReLU));
        }
        else if( act_type ==  "not_ReLU" ){
            activation_type.push_back("not_ReLU");
            activation_f.push_back(std::ptr_fun(f_not_ReLU));
            activation_df.push_back(std::ptr_fun(df_not_ReLU));
        }
        else if( act_type ==  "gaussian" ){
            activation_type.push_back("gaussian");
            activation_f.push_back(std::ptr_fun(f_gaussian));
            activation_df.push_back(std::ptr_fun(df_gaussian));
        }
}

void NeuralNetwork::save(std::string filename) {
    std::ofstream file(filename, std::ofstream::out);

    // read the file 
    if (file.is_open()) {
        
        for(uint i = 0; i < topology.size() ; i++){
            file<<topology[i];
            if(i == topology.size()-1)
                file<<"\n";
            else
                file<<" ";
        }
        
        // topology.size()-1 = weights.size() 
        for (uint i = 0; i < topology.size() - 1; i++) {
            for (uint c = 0; c < weights[i]->cols(); c++) {
                for (uint r = 0; r < weights[i]->rows(); r++) {
                    //store weight
                    file<<weights[i]->coeffRef(r, c);
                    
                    if(r ==  weights[i]->rows()-1 && c != weights[i]->cols()-1)
                        file<<";";
                    else if(r ==  weights[i]->rows()-1 && c == weights[i]->cols()-1)
                        file<<"\n";
                    else
                        file<<" ";
                }
            }
        }
        
    }
    
    file.close();
}




void NeuralNetwork::propagateForward(RowVector& input) {
    // set the input to input layer 
    // block returns a part of the given vector or matrix 
    // block takes 4 arguments : startRow, startCol, blockRows, blockCols 
    
    //std::cout<<"Forward Propagation..."<<std::endl;
    
    (*neuronLayers.front()) = input;
    (*cacheLayers.front()) = input;
    
    // propagate the data forawrd
    for (uint i = 1; i < topology.size(); i++) {
        // already explained above 
        //std::cout<<"  l-"<<i<<": "<<std::endl;
        (*neuronLayers[i]) = (*neuronLayers[i - 1]) * (*weights[i - 1]);
        
        //std::cout<<"     "<<*neuronLayers[i]<<std::endl;
        (*cacheLayers[i]) = (*neuronLayers[i]);
        
        //apply activation function for hidden layers only!
        if(i < topology.size()-1 ){
            // apply the activation function to your network 
            // unaryExpr applies the given function to all elements of CURRENT_LAYER 
            //std::cout<<"     z: "<<*neuronLayers[i]<<std::endl;
            (*neuronLayers[i]) = neuronLayers[i]->unaryExpr(activation_f[i]);
            //std::cout<<"     f(z): "<<*neuronLayers[i]<<std::endl;
        }
        
    }
    
    //std::cout<<"...done"<<std::endl;
}

void NeuralNetwork::calcErrors(RowVector& output) {
    
    //std::cout<<"Calculate Errors..."<<std::endl;
    
    // calculate the errors made by neurons of last layer 
    (*errors.back()) = output - (*neuronLayers.back());

    // error calculation of hidden layers is different 
    // we will begin by the last hidden layer 
    // and we will continue till the first hidden layer 
    for (uint i = topology.size() - 2; i > 0; i--) {
        //std::cout<<"  e-"<<i<<": "<<std::endl;
        (*errors[i]) = (*errors[i + 1]) * (weights[i]->transpose());
        //(*errors[i]) = (weights[i]->transpose()) * (*errors[i + 1]);
        //std::cout<<"     "<<*errors[i]<<std::endl;
        
        (*cacheLayers[i]) = cacheLayers[i]->unaryExpr(activation_df[i]);
        //std::cout<<"     "<<*cacheLayers[i]<<std::endl;
        
        (*errors[i]) = errors[i]->cwiseProduct(*cacheLayers[i]);
        //std::cout<<"     "<<*errors[i]<<std::endl;
        
        //std::cout<<"  W-"<<i<<": "<<std::endl;
        (*deltas_w[i]) = neuronLayers[i]->transpose() * (*errors[i+1]);
        //std::cout<<"["<<*deltas_w[i]<<" ]"<<std::endl;
        
        (*deltas_w[i]) =  learningRate * (*deltas_w[i]);
        //std::cout<<"["<<*deltas_w[i]<<" ]"<<std::endl;
        
        
        //std::cout<<" cols: "<<weights[i]->cols()<<" "<<deltas_w[i]->cols()<<std::endl;
        //std::cout<<" rows: "<<weights[i]->rows()<<" "<<deltas_w[i]->rows()<<std::endl;
        (*weights[i]) = (*weights[i]) + (*deltas_w[i]);
        //std::cout<<"["<<*weights[i]<<" ]"<<std::endl;
    }
    
    //std::cout<<"...done"<<std::endl;
}


void NeuralNetwork::updateWeights_BP(RowVector& output) {
    
    //std::cout<<"Calculate Errors..."<<std::endl;
    
    // calculate the errors made by neurons of last layer 
    (*errors.back()) = output - (*neuronLayers.back());

    // error calculation of hidden layers is different 
    // we will begin by the last hidden layer 
    // and we will continue till the first hidden layer 
    for (uint i = topology.size() - 2; i > 0; i--) {
        
        //compute error
        (*errors[i]) = (*errors[i + 1]) * (weights[i]->transpose());
        (*cacheLayers[i]) = cacheLayers[i]->unaryExpr(activation_df[i]);
        (*errors[i]) = errors[i]->cwiseProduct(*cacheLayers[i]);
        
        //update weights
        (*deltas_w[i]) = neuronLayers[i]->transpose() * (*errors[i+1]);
        (*deltas_w[i]) =  learningRate * (*deltas_w[i]);
        (*weights[i]) = (*weights[i]) + (*deltas_w[i]);
    }
    
}



void NeuralNetwork::updateWeights_RPROP(RowVector& output) {
    
    //taken from:
    //  https://www.cs.cmu.edu/~bhiksha/courses/deeplearning/Fall.2016/pdfs/Rprop.pdf
    
    double delta_max = 1.0;//40;
    double delta_min = 0.00001;
    
    double eta_neg = 0.5;
    double eta_pos = 1.2;
    
    // calculate the errors made by neurons of last layer 
    
    (*errors.back()) = output - (*neuronLayers.back());
    //(*errors.back()) = (*neuronLayers.back()) - output;
    
//    std::cout<<std::endl<<"NEW TRAIN: "<<std::endl;
//    std::cout<<ansi::green<<"opt: "<<output<<ansi::end<<std::endl;
//    std::cout<<"out: "<<(*neuronLayers.back())<<std::endl;
    

    // error calculation of hidden layers is different 
    // we will begin by the last hidden layer 
    // and we will continue till the first hidden layer 
    for (uint i = topology.size() - 2; i > 0; i--) {
        
        //compute error
        (*errors[i]) = (*errors[i + 1]) * (weights[i]->transpose());
        (*cacheLayers[i]) = cacheLayers[i]->unaryExpr(activation_df[i]);
        (*errors[i]) = errors[i]->cwiseProduct(*cacheLayers[i]);
        
//        std::cout<<ansi::red<<(*errors[i + 1])<<ansi::end<<std::endl<<std::endl;
        
        //std::cout<<"ERROR: "<<std::endl;
        //    std::cout<<*errors[i+1]<<std::endl;

        //std::cout<<"OLD ERROR: "<<std::endl;
        //    std::cout<<*errors_old[i+1]<<std::endl;
        
        //update weights
        for (uint c = 0; c < weights[i]->cols(); c++) {
            
            //std::cout<<"    err old "<<errors_old[i+1]->coeffRef(c)<<std::endl;
            //std::cout<<"    err cur "<<errors[i+1]->coeffRef(c)<<std::endl;
            
            Scalar err_sign = errors_old[i+1]->coeffRef(c) * errors[i+1]->coeffRef(c);
            
            //std::cout<<"    err_sign "<<err_sign<<std::endl;
            
            if(err_sign > 0){
                
                deltas_w[i]->col(c) = deltas_w[i]->col(c) * eta_pos;
                deltas_w[i]->col(c) = deltas_w[i]->col(c).cwiseMin( Scalar(delta_max) );
                //std::cout<<"    POS "<<deltas_w[i]->col(c).transpose()<<std::endl;
                
                weights[i]->col(c) = weights[i]->col(c) + ( - sgn<double>( errors[i+1]->coeffRef(c) ) * deltas_w[i]->col(c) );
                
                //for (uint r = 0; r < weights[i]->rows(); r++) {
                //    weights[i]->coeffRef(r,c) = weights[i]->coeffRef(r,c) + ( - sgn<double>( errors[i+1]->coeffRef(c)*weights[i]->coeffRef(r,c) ) * deltas_w[i]->coeffRef(r,c) );
                //}
                
                //std::cout<<"    POS "<<weights[i]->col(c)<<std::endl;
                
                errors_old[i+1]->coeffRef(c) = errors[i+1]->coeffRef(c);
                
            }
            else if(err_sign < 0){
                
                deltas_w[i]->col(c) = deltas_w[i]->col(c) * eta_neg;
                deltas_w[i]->col(c) = deltas_w[i]->col(c).cwiseMax( Scalar(delta_min) );
                //std::cout<<"    NEG "<<deltas_w[i]->col(c)<<std::endl;
                
                errors_old[i+1]->coeffRef(c) = 0.0;
            }
            else {
                
                weights[i]->col(c) = weights[i]->col(c) + ( - sgn<double>( errors[i+1]->coeffRef(c) ) * deltas_w[i]->col(c) );
                //for (uint r = 0; r < weights[i]->rows(); r++) {
                //    weights[i]->coeffRef(r,c) = weights[i]->coeffRef(r,c) + ( - sgn<double>( errors[i+1]->coeffRef(c)*weights[i]->coeffRef(r,c) ) * deltas_w[i]->coeffRef(r,c) );
                //}
                
                //std::cout<<"    NIL "<<weights[i]->col(c)<<std::endl;
                
                errors_old[i+1]->coeffRef(c) = errors[i+1]->coeffRef(c);
                
                //std::cout<<"         err old "<<errors_old[i+1]->coeffRef(c)<<" - "<<errors_old[i+1]<<std::endl;
                //std::cout<<"         err cur "<<errors[i+1]->coeffRef(c)<<" - "<<errors[i+1]<<std::endl;
            }

        }

        
    }
    
}



void NeuralNetwork::propagateBackward(RowVector& output) {
    //calcErrors(output);
    updateWeights_BP(output);
    //std::cout<<"********************** NEW ROUND *******************"<<std::endl;
    //updateWeights_RPROP(output);
}


void NeuralNetwork::train(std::vector<RowVector*> input_data, std::vector<RowVector*> output_data) {
    
    trace.clear();
    
    //normalize input!
    set_input_limits(input_data);
    RowVector normalized_input;
    
    int hits = 0;
    uint out_net = 0;
    uint out_opt = 0;
    
    
    for (uint i = 0; i < input_data.size(); i++) {
        NeuralNetworkStep stp;
        
        normalized_input = normalize_input(input_data[i]);
        
        //std::cout<<" norm: "<< *normalized_input <<std::endl;
        
//        std::cout << "Input to neural network is : " << *input_data[i] << std::endl;
        //propagateForward(*input_data[i]);
        propagateForward(normalized_input);
        
//        std::cout << "Expected output is : " << *output_data[i] << std::endl;
//        std::cout << "Output produced is : " << *neuronLayers.back() << std::endl;
        propagateBackward(*output_data[i]);
        //compute Mean Squared Error (MSE)
//        std::cout << "MSE : " << std::sqrt((*deltas.back()).dot((*deltas.back())) / deltas.back()->size()) << std::endl;
        
        stp.input = *input_data[i];
        stp.output = *neuronLayers.back();
        stp.expected_output = *output_data[i];
        //stp.error = std::sqrt((*errors.back()).dot((*errors.back())) / errors.back()->size());
        stp.error = (stp.output - stp.expected_output).norm();
        
        trace.push_back(stp);
        
        if(stp.error > 10e+20){
            std::cout<<ansi::red<<"ABORT: ERROR IS TOO BIG"<<std::endl;
            std::cout<<"step-"<<i<<", in: "<< stp.input << ", out: " << stp.output << ", out*:" << stp.expected_output << ", err: " << stp.error << std::endl;
//            std::cout<<"TRACE:"<<ansi::end<<std::endl;
//            for( auto k=0; k<trace.size(); k++ )
//                std::cout<<"    step-"<<i<<", in: "<< trace[k].input << ", out: " << trace[k].output << ", out*:" << trace[k].expected_output << ", err: " << trace[k].error << std::endl;
//            std::cout<<"W:"<<std::endl;
//            for( auto k=0; k<weights.size(); k++ )
//                std::cout<<*weights[k]<<std::endl<<std::endl;
            break;
        }
        
        stp.output.maxCoeff(&out_net);
        stp.expected_output.maxCoeff(&out_opt);
        
//        if(i%1000 == 0){
//            std::cout<<"  step-"<<i<<", in: "<< stp.input << ", out: " << stp.output << ", out*:" << stp.expected_output <<std::endl; 
//            std::cout<<"    grad-norm: "<<deltas_w[1]->norm()<<std::endl;
//            std::cout<<ansi::yellow<<"    err: " << stp.error <<", hit: " << out_net <<"|"<< out_opt <<ansi::end<< std::endl;
//        }
        
    }
}


void NeuralNetwork::test(std::vector<RowVector*> input_data, std::vector<RowVector*> output_data) {
    
    set_input_limits(input_data);
    
    int hits = 0;
    uint out_net = 0;
    uint out_opt = 0;
    
    trace.clear();
    
    //normalize input!
    //set_input_limits(input_data);
    RowVector normalized_input;
    
    for (uint i = 0; i < input_data.size(); i++) {
        NeuralNetworkStep stp;
        
        normalized_input = normalize_input(input_data[i]);
        
        //propagateForward(*input_data[i]);
        propagateForward(normalized_input);
        
        stp.input = *input_data[i];
        stp.output = *neuronLayers.back();
        stp.expected_output = *output_data[i];
        //stp.error = std::sqrt((*errors.back()).dot((*errors.back())) / errors.back()->size());
        stp.error = (stp.output - stp.expected_output).norm();
        
        stp.output.maxCoeff(&out_net);
        stp.expected_output.maxCoeff(&out_opt);
        
        if(out_net == out_opt)
            hits++;
        
        trace.push_back(stp);
        
//        if(i%100 == 0){
//            std::cout<<"    step-"<<i<<", in: "<< stp.input << ", out: " << stp.output << ", out*:" << stp.expected_output <<std::endl; 
//            std::cout<<ansi::yellow<<"    err: " << stp.error <<", hit: " << out_net <<"|"<< out_opt <<ansi::end<< std::endl;
//        }
        //usleep(20000);
    }
    
    std::cout<<"HITS: "<<hits<<" out of "<< trace.size() << " tests, acc: "<<ansi::blue<< ( (double) hits)/((double) trace.size()) <<ansi::end<<std::endl;
}



void NeuralNetwork::set_input_limits(std::vector<RowVector*> input_data) {
    
    delete input_max_limit;
    delete input_min_limit;
    
    input_max_limit = new RowVector(input_data[0]->cols());
    input_min_limit = new RowVector(input_data[0]->cols());
    
    *input_max_limit = *input_data[0];
    *input_min_limit = *input_data[0];
    
    //search min and max 
    for (uint i = 0; i < input_data.size(); i++) {
        
        for (uint j = 0; j < input_data[i]->cols(); j++) {
            input_max_limit->coeffRef(j) = input_data[i]->coeffRef(j) > input_max_limit->coeffRef(j) ? input_data[i]->coeffRef(j) : input_max_limit->coeffRef(j);  
            input_min_limit->coeffRef(j) = input_data[i]->coeffRef(j) < input_min_limit->coeffRef(j) ? input_data[i]->coeffRef(j) : input_min_limit->coeffRef(j);
        }
        
    }
    
//    std::cout<<"NN, input_max: "<<*input_max_limit<<std::endl;
//    std::cout<<"NN, input_min: "<<*input_min_limit<<std::endl;
}


RowVector NeuralNetwork::normalize_input(RowVector* data) {
    
    RowVector norm_data;
    norm_data = *data;
    
    //search min and max 
        for (uint j = 0; j < data->cols(); j++) {
            //std::cout<<"norm coeff-"<<j<<std::endl;
            norm_data.coeffRef(j) = ( data->coeffRef(j) - input_min_limit->coeffRef(j) ) / ( input_max_limit->coeffRef(j) - input_min_limit->coeffRef(j) );
            
            
            //std::cout<<"norm coeff-"<<j<<": "<<norm_data.coeffRef(j)<<std::endl;
        }
    
    return norm_data;
}



void NeuralNetwork::writeTrace(std::string filename) {
    std::ofstream file1(filename + "-trace",  std::ofstream::out);
    for (auto r = 0; r < trace.size(); r++) {
        file1 << trace[r].input << "," << trace[r].output << "," << trace[r].expected_output << "," << trace[r].error << std::endl;
    }
    file1.close();
}

// -1 to check the whole trace
double NeuralNetwork::avgLastErrors(int last_n) {
    
    int start;
    
    if(last_n == -1){
        start = 0;
        last_n = trace.size();
    }
    else if(last_n < trace.size()){
        start = trace.size() - last_n;
    }
    else{
        start = 0;
        last_n = trace.size();
    }
    
    double accumulator = 0;
    for (auto r = start; r < trace.size(); r++) {
        //std::cout<<"    in: "<< trace[r].input << ", out: " << trace[r].output << ", out*:" << trace[r].expected_output << ", err: " << trace[r].error << std::endl;
        accumulator += trace[r].error;
    }
    
    return accumulator/( (double) last_n );
}

uint ReadCSV(std::string filename, std::vector<RowVector*>& data) {
    data.clear();
    std::ifstream file(filename);
    std::string line, word;
    // determine number of columns in file 
    getline(file, line, '\n');
    
    std::replace(line.begin(), line.end(), ',', ';');
    std::replace(line.begin(), line.end(), '.', ','); //IF stof works with commas
    
    Scalar sc;
    
    std::stringstream ss(line);
    std::vector<Scalar> parsed_vec;
    while (std::getline(ss, word, ';')) {
        parsed_vec.push_back(Scalar(std::stof(&word[0])));
        //parsed_vec.push_back(Scalar( std::trunc( 10000*std::stof(&word[0]) ) / 10000 ));
        
//        sc = Scalar(std::stof(&word[0]));
//        //sc = Scalar( std::trunc( 100000*std::stof(&word[0]) ) / 100000 );
//                
//        std::cout<<"  sc: "<<sc<<std::endl;
//        parsed_vec.push_back(sc);
        
        
        
    }
    uint cols = parsed_vec.size();
    
    data.push_back(new RowVector(1,cols));
    for (uint i = 0; i < cols; i++) {
        data.back()->coeffRef(0, i) = parsed_vec[i];
    }

    // read the file 
    if (file.is_open()) {
        while (std::getline(file, line, '\n')) {
            
            std::replace(line.begin(), line.end(), ',', ';');
            std::replace(line.begin(), line.end(), '.', ','); //IF stof works with commas
            
            std::stringstream ss(line);
            data.push_back(new RowVector(1, cols));
            uint i = 0;
            while (std::getline(ss, word, ';')) {
                data.back()->coeffRef(0,i) = Scalar(std::stof(&word[0]));
//                sc = Scalar(std::stof(&word[0]));
//                //sc = Scalar( std::trunc( 100000*std::stof(&word[0]) ) / 100000 );
//                //std::cout<<"  sc: "<<sc<<std::endl;
//                data.back()->coeffRef(i) = sc;
                
                i++;
            }
        }
    }
    
    return cols;
}


void DeleteCSV(std::vector<RowVector*>& data) {
    
    for(auto i=0; i< data.size(); i++){
        delete data[i];
    }
    
    data.clear();
    
}


void genData(std::string filename, int size) {
    std::ofstream file1(filename + "-in",  std::ofstream::out);
    std::ofstream file2(filename + "-out",  std::ofstream::out);
    for (uint r = 0; r < size; r++) {
        Scalar x = rand() / Scalar(RAND_MAX);
        Scalar y = rand() / Scalar(RAND_MAX);
        file1 << x << "," << y << std::endl;
        file2 << 2 * x + 10 + y << std::endl;
    }
    file1.close();
    file2.close();
}









}
}






