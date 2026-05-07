#include "Robot.h"

Robot::Robot()
{
    rotateDegree.assign(DOF, 0);

    Init_Position();
    Init_rotateAxis();
    Init_Matrix();
    updateMatrix();
}

Robot::~Robot()
{
    rotateDegree.clear();
    modelMat.clear();
    partsNames.clear();
    Position.clear();
    rotateAxis.clear();
    transMat.clear();
    rotateMat.clear();
}

int Robot::Idx(std::string partName)
{
    return std::find(partsNames.begin(), partsNames.end(), partName) - partsNames.begin();
}

void Robot::Init_Position()
{
    Position.assign(DOF, glm::vec3(0));
    Position[Idx("hand")] = glm::vec3(-30.50f, 70.00f, 27.50f);
    Position[Idx("first_arm")] = glm::vec3(0.00f, 0.00f, 0.00f);
    Position[Idx("second_arm")] = glm::vec3(0.00f, 67.50f, 27.50f);
    Position[Idx("third_arm")] = glm::vec3(0.00f, 171.90f, 27.50f);

    for (int i = 0; i < DOF; i++)
        Position[i] *= 0.001f;
}

void Robot::Init_rotateAxis()
{
    /* 
	In openGL
				Y
				^
				|
				|
				|
				/_________________X
			/		
		/
	Z
	*/

    rotateAxis.resize(DOF, glm::vec3(0));

    rotateAxis[Idx("hand")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("first_arm")] = glm::vec3(0, 1.0f, 0);
    rotateAxis[Idx("second_arm")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("third_arm")] = glm::vec3(0, 0, 1.0f);
}

void Robot::Init_Matrix()
{
    modelMat.assign(DOF + 1, glm::mat4(1.0f));
    transMat.assign(DOF, glm::mat4(1.0f));
    rotateMat.assign(DOF, glm::mat4(1.0f));

    for (int i = 0; i < DOF; i++)
        transMat[i] = glm::translate(glm::mat4(1.0f), Position[i]);
}

void Robot::updateMatrix()
{
    for (int i = 0; i < DOF; i++)
        rotateMat[i] = glm::rotate(glm::mat4(1.0f), rotateDegree[i], rotateAxis[i]);

    modelMat[Idx("first_arm")] = transMat[1] * rotateMat[1];
    modelMat[Idx("second_arm")] = transMat[2] *
                                  glm::inverse(glm::translate(glm::mat4(1.0f), Position[2] - Position[1])) *
                                  rotateMat[1] *
                                  glm::translate(glm::mat4(1.0f), Position[2] - Position[1]) *
                                  rotateMat[2];

    modelMat[Idx("third_arm")] = modelMat[2] *
                                 glm::translate(glm::mat4(1.0f), Position[3] - Position[2]) *
                                 rotateMat[3];

    modelMat[Idx("hand")] = modelMat[3] *
                            glm::translate(glm::mat4(1.0f), Position[0] - Position[3]) *
                            rotateMat[0];
}