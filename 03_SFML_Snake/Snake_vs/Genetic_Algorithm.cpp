#include "Genetic_Algorithm.h"

Genetic_Algorithm::Genetic_Algorithm(int _popSize, float _cross_rate, float _mutate_rate, int _elitism_num, int _minval, int _maxval,float _precision)
{
    popSize = _popSize;
    cross_rate = _cross_rate;
    mutate_rate = _mutate_rate;
    elitism_num = _elitism_num;
    minval = _minval;
    maxval = _maxval;
    precision = _precision;

    this->initVariables();
}

Genetic_Algorithm::~Genetic_Algorithm()
{
    this->Gene_Weight.clear();
    this->Gene_Bias.clear();

    this->Selected_Weight.clear();
    this->Selected_Bias.clear();

    this->fitness.clear();
    this->select_term.clear();
}

void Genetic_Algorithm::initVariables()
{
    this->selected_num = this->popSize / 2;
    this->gene_len = static_cast<int>(ceil(log2(1 + (static_cast<float>(maxval - minval) + 1.0) / precision)));

    this->fitness.resize(this->popSize);
    this->select_term.resize(selected_num);
}

void Genetic_Algorithm::SetVariables(int Weight_sum, int Bias_sum)
{
    std::vector<std::string> temp_s;
    temp_s.resize(Weight_sum);
    Gene_Weight.resize(popSize, temp_s);

    temp_s.resize(Bias_sum);
    Gene_Bias.resize(popSize, temp_s);

    temp_s.resize(Weight_sum);
    Selected_Weight.resize(selected_num, temp_s);

    temp_s.resize(Bias_sum);
    Selected_Bias.resize(selected_num, temp_s);
}

//vector -> string
void Genetic_Algorithm::Encoding(std::vector<std::vector<float>> Selected_Weight_f, std::vector<std::vector<float>> Selected_Bias_f)
{
    auto lambda = [=](double x_val)
    {
        int index = static_cast<int>(ceil(0 + (x_val - this->minval) * (pow(2, this->gene_len) - 1.0 - 0.0) / (this->maxval - this->minval)));
        std::string result;

        while (index)
        {
            result += index % 2 == 0 ? "0" : "1";
            index /= 2;
        }
        std::reverse(result.begin(), result.end());
        result.insert(0, this->gene_len - result.length(), '0');

        return result;
    };

    for (size_t i = 0; i < Selected_Weight_f.size(); i++)
        std::transform(Selected_Weight_f[i].begin(), Selected_Weight_f[i].end(), Selected_Weight[i].begin(), lambda);

    for (size_t i = 0; i < Selected_Bias_f.size(); i++)
        std::transform(Selected_Bias_f[i].begin(), Selected_Bias_f[i].end(), Selected_Bias[i].begin(), lambda);
}

//string -> vector
void Genetic_Algorithm::Decoding(std::vector<std::vector<float>> *new_Weight, std::vector<std::vector<float>> *new_Bias)
{
    auto lambda = [=](std::string x_DEC_val)
    {
        long val = strtol(x_DEC_val.c_str(), NULL, 2);
        float denominator = static_cast<float>(powf(2.0f, static_cast<float>(this->gene_len)) - 1.0f);
        if (denominator == 0.0f) return 0.0f;
        return this->minval + (this->maxval - this->minval) * (static_cast<float>(val) - 0.0f) / denominator;
    };

    for (size_t i = 0; i < new_Weight->size(); i++)
        std::transform(Gene_Weight[i].begin(), Gene_Weight[i].end(), new_Weight->at(i).begin(), lambda);

    for (size_t i = 0; i < new_Bias->size(); i++)
        std::transform(Gene_Bias[i].begin(), Gene_Bias[i].end(), new_Bias->at(i).begin(), lambda);
}

void Genetic_Algorithm::Run(std::vector<std::vector<float>> &Weight, std::vector<std::vector<float>> &Bias)
{
    if (Selected_Weight.size() == 0)
        this->SetVariables(Weight.front().size(), Bias.front().size());

    this->Selection();
    this->ConvertVector2String(Weight, Bias);
    this->Crossover();
    this->Mutation();
    this->Decoding(&Weight, &Bias);
    this->iter++;
}

void Genetic_Algorithm::Fitness(int length, int Now_pop, int Now_step)
{
    double result = 0.0;
    double deltaL = static_cast<double>(length - LENGTH_INIT);

    if (this->iter < 430) {
        result = pow(deltaL, 3.0) * Now_step;
    }
    else {
        result = pow(deltaL * 2.0, 2.0) * pow(static_cast<double>(Now_step), 1.5);
    }
    fitness.at(Now_pop) = static_cast<float>(result);

    if (fitness.at(Now_pop) > Best_fitness)
        Best_fitness = fitness.at(Now_pop);
}

// void Roulette_Wheel()
// {
//     //Roulette Wheel Selection
//     srand(time(NULL));
//     int sum = std::accumulate(fitness->begin(), fitness->end(), 0);
//     int j = 0;
//     float rate;
//     for (auto i = 0; i < chosen_per_Gen; i++)
//     {
//         rate = (float)rand() / RAND_MAX;
//         j = 0;
//         while (rate > 0)
//         {
//             rate -= (float)fitness->at(j) / sum;
//             j++;
//         }
//         chosen_gen_term->at(i) = j - 1;
//     }
//     return 0;
// }

void Genetic_Algorithm::ConvertVector2String(std::vector<std::vector<float>> Weight, std::vector<std::vector<float>> Bias)
{
    std::vector<std::vector<float>> Selected_Weight_f;
    std::vector<std::vector<float>> Selected_Bias_f;
    std::vector<float> temp_f;
    temp_f.resize(Weight.front().size());
    Selected_Weight_f.resize(selected_num, temp_f);

    temp_f.resize(Bias.front().size());
    Selected_Bias_f.resize(selected_num, temp_f);

    for (int i = 0; i < selected_num; i++)
    {
        Selected_Weight_f.at(i) = Weight.at(select_term.at(i));
        Selected_Bias_f.at(i) = Bias.at(select_term.at(i));
    }

    this->Encoding(Selected_Weight_f, Selected_Bias_f);
}

int compare(const void *a, const void *b)
{
    //index 0 is greater than index 1
    return *(float *)a < *(float *)b ? 1 : -1;
}

void Genetic_Algorithm::Selection()
{
    std::vector<float> fitness_sort = fitness;
    qsort(fitness_sort.data(), fitness_sort.size(), sizeof(fitness_sort[0]), compare);

    ////Elite selection
    // auto isNotZero = [](float fitness)
    // { return (fitness > 0) == 1; };
    // int num_Notzero = std::count_if(fitness_sort.begin(), fitness_sort.end(), isNotZero);
    // int elitism = num_Notzero < elitism_num ? num_Notzero : elitism_num;

    int start_idx = 0;
    for (int sort_idx = 0; sort_idx < elitism_num; sort_idx++)
    {
        if (sort_idx > 0 && fitness_sort.at(sort_idx) == fitness_sort.at(sort_idx - 1))
            start_idx = select_term.at(sort_idx - 1) + 1;
        else
            start_idx = 0;

        select_term.at(sort_idx) = std::find(fitness.begin() + start_idx, fitness.end(), fitness_sort.at(sort_idx)) - fitness.begin();
    }

    //Tournament Selection
    srand(static_cast<unsigned int>(time(NULL)));
    int pop[2];

    //TODO It may delete some zero fitness to reporduce generation
    //TODO if fitness equal zero than it didn't help better generation
    for (size_t i = elitism_num; i < select_term.size(); i++)
    {
        pop[0] = rand() % popSize;
        pop[1] = rand() % popSize;
        select_term.at(i) = fitness.at(pop[0]) > fitness.at(pop[1]) ? pop[0] : pop[1];
    }

    std::shuffle(select_term.begin(), select_term.end(), std::default_random_engine());
}

// void Arithmetic_Crossover()
// {
// srand(time(NULL));
// //Arithmetic Crossover
// float alpha;
// int temp_sum = 0;
// for (auto pop = 0; pop < chosen_per_Gen; pop++)
// {
//     total_Weight.at(pop) = old_Weight.at(chosen_gen_term.at(pop));
//     total_Bias.at(pop) = old_Bias.at(chosen_gen_term.at(pop));
// }
// for (int pop = chosen_per_Gen; pop < POPULATION - chosen_per_Gen; pop++)
// {
//     alpha = (float)rand() / RAND_MAX;
//     for (int j = 0; j < old_Weight[0].size(); j++)
//     {
//         total_Weight.at(pop).at(j) = (1 - alpha) * old_Weight.at(chosen_gen_term.at(temp_sum)).at(j);
//         total_Weight.at(pop).at(j) += alpha * old_Weight.at(chosen_gen_term.at(temp_sum + 1)).at(j);
//         if (temp_sum == chosen_per_Gen - 2)
//             temp_sum = 0;
//         else
//             temp_sum += 2;
//     }
//     for (int j = 0; j < old_Bias[0].size(); j++)
//     {
//         total_Bias.at(pop).at(j) = (1 - alpha) * old_Bias.at(chosen_gen_term.at(temp_sum)).at(j);
//         total_Bias.at(pop).at(j) += alpha * old_Bias.at(chosen_gen_term.at(temp_sum + 1)).at(j);
//         if (temp_sum == chosen_per_Gen - 2)
//             temp_sum = 0;
//         else
//             temp_sum += 2;
//     }
// }
// }
char random_mask() { return rand() % 2 == 0 ? '1' : '0'; };
void Genetic_Algorithm::Crossover()
{
    //uniform crossover

    //generate mask
    std::string mask;
    mask.resize(this->gene_len);

    srand(static_cast<unsigned int>(time(NULL)));
    /*
                 Weight_term
           - - - - - - - - - -                  idx
           -                          ---> ----------------
   popsize -                               1010101101010101
           -
           -
           -
    */
    //copy selectedVector to geneVector
    /*
    *  selectedVector[0] = geneVector[0] geneVector[2]
    *  selectedVector[1] = geneVector[1] geneVector[3]
    *    selectedVector       geneVector
    *    0                        0
    *                             1
    *                             2
    *    1                        3
    */
    for (int selected_term = 0; selected_term < selected_num; selected_term += 2)
    {
        for (int select_repeat = 0; select_repeat < 2; select_repeat++)
        {
            for (int gene_repeat = 0; gene_repeat < 2; gene_repeat++)
            {
                Gene_Weight.at(2 * selected_term + select_repeat + 2 * gene_repeat) = Selected_Weight.at(selected_term + select_repeat);
                Gene_Bias.at(2 * selected_term + select_repeat + 2 * gene_repeat) = Selected_Bias.at(selected_term + select_repeat);

                if (selected_num % 2 != 0 && selected_term == selected_num - 1)
                {
                    Gene_Weight.back() = Selected_Weight.at(selected_term + select_repeat);
                    Gene_Bias.back() = Selected_Bias.at(selected_term + select_repeat);
                    break;
                }
                    
            }

            if (selected_num % 2 != 0 && selected_term == selected_num - 1)
                break;
        }
    }

    //ERROR TODO selection might be popSize/2 and Crossover should be selection[0] and selection[1] create four offspring
    for (int pop = 0; pop < popSize; pop += 2)
    {
        for (size_t Weight_term = 0; Weight_term < Gene_Weight.front().size(); Weight_term++)
        {
            std::generate(mask.begin(), mask.end(), random_mask);

            for (size_t idx = 0; idx < mask.length(); idx++)
            {
                if (mask.at(idx) == '1' &&
                    Gene_Weight.at(pop).at(Weight_term).at(idx) != Gene_Weight.at(pop + 1).at(Weight_term).at(idx))
                {
                    std::swap(Gene_Weight.at(pop).at(Weight_term).at(idx),
                        Gene_Weight.at(pop + 1).at(Weight_term).at(idx));
                }
            }
        }

        for (size_t Bias_term = 0; Bias_term < Gene_Bias.front().size(); Bias_term++)
        {
            for (size_t idx = 0; idx < mask.length(); idx++)
            {
                if (mask.at(idx) == '1' &&
                    Gene_Bias.at(pop).at(Bias_term).at(idx) != Gene_Bias.at(pop + 1).at(Bias_term).at(idx))
                {
                    std::swap(Gene_Bias.at(pop).at(Bias_term).at(idx),
                        Gene_Bias.at(pop + 1).at(Bias_term).at(idx));
                }
            }
        }
    }
}
//decimal point version
// int start, end, temp;
// for (auto pop = 0; pop < POPULATION; pop++)
// {
//     if (((float)rand() / RAND_MAX) < mutation)
//     {
//         //Weight mutation
//         //TODO index
//         start = round((float)rand() / RAND_MAX * Weight_sum);
//         end = round((float)rand() / RAND_MAX * Weight_sum);
//         if (start > end)
//         {
//             temp = end;
//             end = start;
//             start = temp;
//         }
//         std::generate(total_Weight.at(pop).begin() + start, total_Weight.at(pop).begin() + end, []()
//                       { return 2 * static_cast<float>(rand()) / RAND_MAX - 1; });
//         //Bias mutation
//         start = round((float)rand() / RAND_MAX * Bias_sum);
//         end = round((float)rand() / RAND_MAX * Bias_sum);
//         if (start > end)
//         {
//             temp = end;
//             end = start;
//             start = temp;
//         }
//         std::generate(total_Bias.at(pop).begin() + start, total_Bias.at(pop).begin() + end, []()
//                       { return 2 * static_cast<float>(rand()) / RAND_MAX - 1; });
//     }
// }

void Genetic_Algorithm::Mutation()
{
    srand(static_cast<unsigned int>(time(NULL)));
    float rate;
    for (int pop = 0; pop < popSize; pop++)
    {
        for (size_t Weight_term = 0; Weight_term < Gene_Weight.front().size(); Weight_term++)
        {
            for (int idx = 0; idx < this->gene_len; idx++)
            {
                rate = static_cast<float>(rand()) / RAND_MAX;
                if (rate < mutate_rate)
                {
                    if (Gene_Weight.at(pop).at(Weight_term).at(idx) == '1')
                        Gene_Weight.at(pop).at(Weight_term).at(idx) = '0';
                    else
                        Gene_Weight.at(pop).at(Weight_term).at(idx) = '1';
                }
            }
        }

        for (size_t Bias_term = 0; Bias_term < Gene_Bias.front().size(); Bias_term++)
        {
            for (int idx = 0; idx < this->gene_len; idx++)
            {
                rate = static_cast<float>(rand()) / RAND_MAX;
                if (rate < mutate_rate)
                {
                    if (Gene_Bias.at(pop).at(Bias_term).at(idx) == '1')
                        Gene_Bias.at(pop).at(Bias_term).at(idx) = '0';
                    else
                        Gene_Bias.at(pop).at(Bias_term).at(idx) = '1';
                }
            }
        }
    }
}