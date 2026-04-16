#pragma once

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>
#include <algorithm>

const int DOF = 16;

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
            "left_palm",
            "left_lower_arm",
            "left_upper_arm",
            "left_leg",
            "left_thigh",
            "left_calf",
            "left_feet",
            "waist",
            "head",
            "right_feet",
            "right_calf",
            "right_thigh",
            "right_leg",
            "right_upper_arm",
            "right_lower_arm",
            "right_palm",
            "chest"};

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