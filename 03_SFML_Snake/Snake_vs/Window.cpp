#include "Window.h"

Window::Window(std::vector<int> layer)
{
    Layer = layer;
    this->initVariables();
    this->initWindow();
    this->initNeuronNetwork();
}

Window::~Window()
{
    this->Layer.clear();
    this->offset_y.clear();
}

void Window::clear()
{
    window_ptr->clear();
}

void Window::display()
{
    window_ptr->display();
}

void Window::pollEvents()
{
    while (this->window_ptr->pollEvent(this->event))
    {
        switch (this->event.type)
        {
        case sf::Event::Closed:
            this->window_ptr->close();
            break;
        case sf::Event::KeyPressed:
            if (this->event.key.code == sf::Keyboard::Escape)
                this->window_ptr->close();
            else if (
                this->event.key.code == sf::Keyboard::W ||
                this->event.key.code == sf::Keyboard::A ||
                this->event.key.code == sf::Keyboard::S ||
                this->event.key.code == sf::Keyboard::D)
            {
                this->pressedKey = static_cast<char>(this->event.key.code - sf::Keyboard::A + 'A');
            }
            break;
        }
    }
}

bool const Window::isRunning() const
{
    return this->window_ptr->isOpen();
}

void Window::initWindow()
{
    this->window_ptr = new sf::RenderWindow(sf::VideoMode(WIDTH, HEIGHT), "Greedy Snake", sf::Style::Close);

    this->window_ptr->setFramerateLimit(60);
}

void Window::initVariables()
{
    this->window_ptr = nullptr;
    this->HighestScore = 0;
}

void Window::DrawFrame()
{
    sf::RectangleShape frame;
    frame.setSize(sf::Vector2f(SNAKE_WINDOW_W, SNAKE_WINDOW_H));
    frame.setPosition(UpperLeft_x, UpperLeft_y);
    frame.setFillColor(sf::Color::Black);
    frame.setOutlineThickness(Frame_Thickness);
    this->window_ptr->draw(frame);
}

void Window::DrawLines(Position pos_from, Position pos_to, RGB color)
{
    // Draw lines from position (x1,y1) to position (x2,y2)

    int dx = pos_to.x - pos_from.x;
    int dy = pos_to.y - pos_from.y;
    float length = hypotf(static_cast<float>(dx), static_cast<float>(dy));
    float angle = rad2degree(atan2(static_cast<float>(dy), static_cast<float>(dx)));

    sf::RectangleShape line;
    line.setSize(sf::Vector2f(length, Weight_Thickness));
    line.setPosition(static_cast<float>(pos_from.x), static_cast<float>(pos_from.y));
    line.rotate(angle);
    line.setFillColor(sf::Color(color.R, color.G, color.B));
    this->window_ptr->draw(line);
}

void Window::DrawRectangle(Position pos, int Size, RGB color)
{
    sf::RectangleShape rec;
    rec.setSize(sf::Vector2f(Size - 2.0f * BLOCKSPACING, Size - 2.0f * BLOCKSPACING));
    rec.setPosition(static_cast<float>(pos.x + BLOCKSPACING), static_cast<float>(pos.y + BLOCKSPACING));
    rec.setFillColor(sf::Color(color.R, color.G, color.B));
    this->window_ptr->draw(rec);
}

void Window::DrawCircle(Position pos, int radius, RGB color)
{
    sf::CircleShape circle;
    circle.setPosition(static_cast<float>(pos.x - radius), static_cast<float>(pos.y - radius));
    circle.setRadius(static_cast<float>(radius));
    circle.setFillColor(sf::Color(color.R, color.G, color.B));
    this->window_ptr->draw(circle);
}

void Window::DrawSnake(int length, std::vector<int> x, std::vector<int> y)
{
    Position pos;
    RGB color;
    for (auto i = 0; i < length; i++)
    {
        pos.x = x.at(i);
        pos.y = y.at(i);

        if (i == 0)
            color = { 65, 105, 225 };
        else
            color = { 255, 255, 255 };

        DrawRectangle(pos, TILE, color);
    }
}

void Window::DrawApple(int Applex, int Appley)
{
    Position pos;
    pos.x = Applex;
    pos.y = Appley;
    RGB color = { 227, 23, 13 };
    DrawRectangle(pos, TILE, color);
}

void Window::initNeuronNetwork()
{

    Layer_sum = Layer.size();
    offset_y.resize(Layer_sum);

    //calculate first neuron position of y = (window Height - (first_layer_sum + 1) *spacing) /2
    //(Layer.front() + 1) => +1 for Bias
    offset_y.front() = (HEIGHT - (Layer.front() + 1) * Network_spacing_y) / 2;

    for (int i = 0; i < Layer_sum - 1; i++)
        offset_y.at(i + 1) = offset_y.at(i) + (Layer.at(i) - Layer.at(i + 1)) * Network_spacing_y / 2;
}

void Window::DrawNeuron(std::vector<float> Neuron, std::vector<float> Bias)
{
    int temp_Neuron = 0;
    Position pos;
    RGB color;
    int isBias = 0;
    for (auto layer = 0; layer < Layer_sum; layer++)
    {
        pos.x = Network_spacing_x * layer + Network_offset_x;

        isBias = layer != (Layer_sum - 1) ? 1 : 0;

        for (auto rows = 0; rows < Layer.at(layer) + isBias; rows++)
        {
            pos.y = offset_y.at(layer) + Network_spacing_y * rows;

            if (isBias && rows == 0)
            {
                if (Bias.at(layer) < 0)
                    color = { 255, 255, 255 };
                else
                    color = { 124, 252, 0 };
            }
            else
            {
                if (Neuron.at(temp_Neuron + rows) < 0.5)
                    color = { 255, 255, 255 };
                else
                    color = { 124, 252, 0 };
            }

            DrawCircle(pos, Neuron_radius, color);
        }

        temp_Neuron += Layer.at(layer);
    }
}

void Window::DrawWeight(std::vector<float> Weight)
{
    int temp_Weight = 0;
    Position pos_from;
    Position pos_to;
    RGB color;
    int isBias;

    for (auto layer = 1; layer < Layer_sum; layer++)
    {
        pos_from.x = Network_offset_x + Network_spacing_x * (layer - 1) + Neuron_radius;

        isBias = layer != (Layer_sum - 1) ? 1 : 0;

        for (auto rows = isBias; rows < Layer.at(layer) + isBias; rows++)
        {
            pos_to.x = Network_offset_x + Network_spacing_x * layer - Neuron_radius;
            pos_to.y = offset_y.at(layer) + Network_spacing_y * rows;

            for (auto rows_last = 0; rows_last < Layer.at(layer - 1) + 1; rows_last++)
            {
                pos_from.y = offset_y.at(layer - 1) + Network_spacing_y * rows_last;

                if (Weight.at(temp_Weight) < 0)
                    color = { 255, 69, 0 };
                else
                    color = { 0, 0, 255 };

                DrawLines(pos_from, pos_to, color);
                temp_Weight++;
            }
        }
    }
}

void Window::DrawText(Position pos, RGB color, std::string str)
{
    sf::Font font;
    if (!font.loadFromFile("C:\\Windows\\Fonts\\msjh.ttc"))
        printf("Error loading font!\n");

    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(TextSize);
    text.setFillColor(sf::Color(color.R, color.G, color.B));
    text.setPosition(static_cast<float>(pos.x), static_cast<float>(pos.y));
    this->window_ptr->draw(text);
}

void Window::updateTimeBoard(double startTime, double NowTime)
{
    Position TimeBoard = { 350, 100 };
    RGB color = { 255, 255, 255 };
    char str[50];
    int hours = static_cast<int>(floor((NowTime - startTime) / (60 * 60 * CLOCKS_PER_SEC)));
    int mins = static_cast<int>(floor((NowTime - startTime) / (60 * CLOCKS_PER_SEC)) - hours * 60);
    int secs = static_cast<int>(floor((NowTime - startTime) / (CLOCKS_PER_SEC))) % 60;
    sprintf_s(str, sizeof(str), "RunTime %2d h %2d m %2d s", hours, mins, secs);
    DrawText(TimeBoard, color, str);
}

void Window::updateGenBoard(int generation, int population, float bestFitness, int stepLeft)
{
    Position GenBoard = { 800, 100 };
    Position pos;
    RGB color = { 255, 255, 255 };
    char str[50];

    pos = { GenBoard.x, GenBoard.y + 0 * TextLeading };
    DrawText(pos, color, "Generation: " + std::to_string(generation));

    pos = { GenBoard.x, GenBoard.y + 1 * TextLeading };
    DrawText(pos, color, "Population: " + std::to_string(population));

    pos = { GenBoard.x, GenBoard.y + 2 * TextLeading };
    sprintf_s(str, sizeof(str), "%.2f", bestFitness);
    std::string newstr = str;
    DrawText(pos, color, "Best Fitness: " + newstr);

    pos = { GenBoard.x, GenBoard.y + 3 * TextLeading };
    DrawText(pos, color, "Step Left: " + std::to_string(stepLeft));
}

void Window::updateScoreBoard(int score)
{
    Position ScoreBoard = { 800, 800 };
    Position pos;
    RGB color = { 255, 255, 255 };

    if (score > HighestScore)
        HighestScore = score;

    pos = { ScoreBoard.x, ScoreBoard.y + 0 * TextLeading };
    DrawText(pos, color, "Score: " + std::to_string(score));

    pos = { ScoreBoard.x, ScoreBoard.y + 1 * TextLeading };
    DrawText(pos, color, "Highest Score: " + std::to_string(HighestScore));
}

void Window::OutputText()
{
    Position OutputText;
    OutputText.x = Network_spacing_x * (Layer_sum - 1) + Network_offset_x + 2 * Neuron_radius;
    OutputText.y = offset_y.at(Layer.at(Layer_sum - 1) - 1) - TextSize / 2;
    Position pos;
    RGB color = { 255, 255, 255 };

    pos = { OutputText.x, OutputText.y + 0 * Network_spacing_y };
    DrawText(pos, color, "Up");

    pos = { OutputText.x, OutputText.y + 1 * Network_spacing_y };
    DrawText(pos, color, "Left");

    pos = { OutputText.x, OutputText.y + 2 * Network_spacing_y };
    DrawText(pos, color, "Down");

    pos = { OutputText.x, OutputText.y + 3 * Network_spacing_y };
    DrawText(pos, color, "Right");
}

void Window::NetworkText()
{
    Position NetworkText = { 400, 850 };
    Position pos;
    RGB color;

    pos = { NetworkText.x + 0 * TextLeading, NetworkText.y };
    color = { 255, 0, 0 };
    DrawText(pos, color, "Red < 0");

    pos = { NetworkText.x + 3 * TextLeading, NetworkText.y };
    color = { 0, 0, 255 };
    DrawText(pos, color, "Blue > 0");
}

void Window::BoardText()
{
    this->OutputText();
    this->NetworkText();
}