#include <Eigen/Dense>
using namespace Eigen;

class NN
{
public:
    int Layer;
    int *arr;
    int Neuron_sum = 0;
    int Weight_sum = 0;
    VectorXf Activation;
    VectorXf Weight;

    float *Output;

    NN(int _Layer, int *_arr);

    double Sigmoid(double num);
    void Front_propagation(float *Bias, double *Input);
    void Graphic(int Now_pop, int height);
    void CircleColorSet(int R, int G, int B, int circlex, int circley, int radius);
    void Initialize(char str, float *New_Weight_ADDR);
    void Description(char type, int left, int top, int offset);
};