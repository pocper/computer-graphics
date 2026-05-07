#pragma once

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>
#include <algorithm>

const int DOF = 4;

class Robot
{
public:
    Robot();
    ~Robot();

    std::vector<float> rotateDegree;
    std::vector<glm::mat4> modelMat;

    void updateMatrix();

    std::vector<std::string> partsNames =
        {
            "hand",
            "first_arm",
            "second_arm",
            "third_arm",
            "body"};

private:
    std::vector<glm::vec3> Position; //Renamed to Position
    std::vector<glm::vec3> rotateAxis;

    std::vector<glm::mat4> transMat;
    std::vector<glm::mat4> rotateMat;

    void Init_Position();
    void Init_rotateAxis();
    void Init_Matrix();

    int Idx(std::string partName);
};