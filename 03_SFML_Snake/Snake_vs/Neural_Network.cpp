#include "Neural_Network.h"

#define Sigmoid(num) (1 / (1 + exp(-num)))

Neural_Network::Neural_Network(std::vector<int> layer)
{
    Layer = layer;
    this->SetVariables();
    this->init();
}

Neural_Network::~Neural_Network()
{
    Layer.clear();
    Neuron.clear();
    Weight.clear();
    Bias.clear();
}

void Neural_Network::SetVariables()
{
    Neuron_sum = std::accumulate(Layer.begin(), Layer.end(), 0);
    Layer_sum = Layer.size();

    for (auto i = 0; i < Layer_sum - 1; i++)
        Weight_sum += (Layer.at(i) + 1) * Layer.at(i + 1);

    Neuron.resize(Neuron_sum);
    Weight.resize(Weight_sum);
    Bias.resize(Layer_sum - 1);
}

void Neural_Network::init()
{
    //initial Neuron
    std::fill(Neuron.begin(), Neuron.end(), 0);
}

void Neural_Network::GenerateVector()
{
    srand(time(NULL));
    //initial Weight
    std::generate(Weight.begin(), Weight.end(), []()
                  { return 2 * static_cast<float>(rand()) / RAND_MAX - 1; });
    //initial Bias
    std::generate(Bias.begin(), Bias.end(), []()
                  { return 2 * static_cast<float>(rand()) / RAND_MAX - 1; });
}

void Neural_Network::saveVector(std::vector<float> *new_Weight, std::vector<float> *new_Bias)
{
    new_Weight->assign(Weight.begin(), Weight.end());
    new_Bias->assign(Bias.begin(), Bias.end());
}

void Neural_Network::loadVector(std::vector<float> new_Weight, std::vector<float> new_Bias)
{
    Weight.assign(new_Weight.begin(), new_Weight.end());
    Bias.assign(new_Bias.begin(), new_Bias.end());
}

void Neural_Network::Front_propagation(std::vector<float> Input)
{
    //calculate Front_propagation
    int temp_WeightSum = 0;
    float val;
    int begin, end;
    //i = ith columns              |    ------------>i
    //j = Activation in i cols     |    |
    //k = Activation in i-1 cols   >k   >j
    // for (auto layer = 0; layer < Layer_sum; layer++)
    // {
    //     //First Layer
    //     if (layer == 0)
    //     {
    //         //copy Input to first layer
    //         std::copy(Input.begin(), Input.begin() + Layer.front(), &Neuron.front());
    //         temp_NeuronsSum += Layer.front();
    //     }
    //     //Hidden Layer and output Layer
    //     if (layer != 0)
    //     {
    //         begin = std::accumulate(Layer.begin(), Layer.begin() + layer - 1, 0);
    //         end = begin + Layer[layer - 1];
    //         for (auto rows = 0; rows < Layer.at(layer); rows++)
    //         {
    //             Neuron.at(temp_NeuronsSum + rows) = 0;
    //             for (auto col_last = begin; col_last < end; col_last++)
    //             {
    //                 Neuron.at(temp_NeuronsSum + rows) += Neuron.at(col_last) * Weight.at(temp_WeightSum);
    //                 temp_WeightSum++;
    //             }
    //             Neuron.at(temp_NeuronsSum + rows) = Sigmoid(Neuron.at(temp_NeuronsSum + rows) + Bias.at(layer - 1));
    //         }
    //         temp_NeuronsSum += Layer.at(layer);
    //     }
    // }

    // copy Input to first layer
    std::copy(Input.begin(), Input.begin() + Layer.front(), &Neuron.front());

    //Hidden Layer and output Layer
    for (auto layer = 1; layer < Layer_sum; layer++)
    {
        begin = std::accumulate(Layer.begin(), Layer.begin() + layer - 1, 0);
        end = begin + Layer[layer - 1];
        for (auto rows = 0; rows < Layer.at(layer); rows++)
        {
            val = Bias[layer - 1] * Weight.at(temp_WeightSum);
            temp_WeightSum++;

            val += std::inner_product(Neuron.begin() + begin, Neuron.begin() + end, Weight.begin() + temp_WeightSum, 0.0);
            Neuron.at(end + rows) = Sigmoid(val);
            temp_WeightSum += Layer[layer - 1];
        }
    }
}

std::vector<char> Neural_Network::Output()
{
    //int max_index = std::max_element(Neuron.end() - Layer.back(), Neuron.end()) - Neuron.begin();
    std::vector<int> max_index(2);
    max_index.at(0) = std::max_element(Neuron.end() - Layer.back(), Neuron.end()) - Neuron.begin();
    max_index.at(1) = std::min_element(Neuron.end() - Layer.back(), Neuron.end()) - Neuron.begin();

    for (int i = Neuron.size() - Layer.back(); i < Neuron.size(); i++)
    {
        if (i != max_index.at(0) && Neuron.at(i) > Neuron.at(max_index[1]))
            max_index[1] = i;
    }

    std::vector<char> max_index_c(2);
    max_index_c.at(0) = table[max_index[0] - (Neuron.size() - Layer.size())];
    max_index_c.at(1) = table[max_index[1] - (Neuron.size() - Layer.size())];


    return max_index_c;
}