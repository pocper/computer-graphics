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
    Position[Idx("left_upper_arm")] = glm::vec3(61.60f, -17.40f, 20.00f);
    Position[Idx("left_lower_arm")] = glm::vec3(76.10f, -17.40f, 47.50f);
    Position[Idx("left_palm")] = glm::vec3(48.60f, -70.80f, 19.90f);

    Position[Idx("right_upper_arm")] = glm::vec3(-61.60f, -17.40f, 20.00f);
    Position[Idx("right_lower_arm")] = glm::vec3(-76.10f, -17.40f, 47.50f);
    Position[Idx("right_palm")] = glm::vec3(-48.60f, -70.80f, 19.90f);

    Position[Idx("waist")] = glm::vec3(0.00f, -55.30f, 0.00f);

    Position[Idx("left_leg")] = glm::vec3(31.80f, -93.90f, 38.60f);
    Position[Idx("left_thigh")] = glm::vec3(4.30f, -124.90f, 11.10f);
    Position[Idx("left_calf")] = glm::vec3(4.40f, -178.30f, 11.10f);
    Position[Idx("left_feet")] = glm::vec3(4.50f, -231.70f, 11.10f);

    Position[Idx("right_leg")] = glm::vec3(-31.80f, -93.90f, 38.60f);
    Position[Idx("right_thigh")] = glm::vec3(-4.30f, -124.90f, 11.10f);
    Position[Idx("right_calf")] = glm::vec3(-4.40f, -178.30f, 11.10f);
    Position[Idx("right_feet")] = glm::vec3(-4.50f, -231.70f, 11.10f);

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

    rotateAxis[Idx("left_palm")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("left_upper_arm")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("left_lower_arm")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("left_leg")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("left_thigh")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("left_calf")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("left_feet")] = glm::vec3(1.0f, 0, 0);

    rotateAxis[Idx("waist")] = glm::vec3(0, 1.0f, 0);
    rotateAxis[Idx("head")] = glm::vec3(0, 1.0f, 0);

    rotateAxis[Idx("right_feet")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("right_calf")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("right_thigh")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("right_leg")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("right_upper_arm")] = glm::vec3(1.0f, 0, 0);
    rotateAxis[Idx("right_lower_arm")] = glm::vec3(0, 0, 1.0f);
    rotateAxis[Idx("right_palm")] = glm::vec3(1.0f, 0, 0);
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

    modelMat[Idx("head")] = transMat[8] * rotateMat[8];

    modelMat[Idx("left_upper_arm")] = transMat[2] * rotateMat[2];

    modelMat[Idx("left_lower_arm")] = transMat[1] *
                                      glm::inverse(glm::translate(glm::mat4(1.0f), Position[1] - Position[2])) *
                                      rotateMat[2] *
                                      glm::translate(glm::mat4(1.0f), Position[1] - Position[2]) *
                                      rotateMat[1];

    modelMat[Idx("left_palm")] = modelMat[1] *
                                 glm::translate(glm::mat4(1.0f), Position[0] - Position[1]) *
                                 rotateMat[0];

    modelMat[Idx("right_upper_arm")] = transMat[13] * rotateMat[13];

    modelMat[Idx("right_lower_arm")] = transMat[14] *
                                       glm::inverse(glm::translate(glm::mat4(1.0f), Position[14] - Position[13])) *
                                       rotateMat[13] *
                                       glm::translate(glm::mat4(1.0f), Position[14] - Position[13]) *
                                       rotateMat[14];

    modelMat[Idx("right_palm")] = modelMat[14] *
                                  glm::translate(glm::mat4(1.0f), Position[15] - Position[14]) *
                                  rotateMat[15];

    modelMat[Idx("waist")] = transMat[7] * rotateMat[7];

    modelMat[Idx("left_leg")] = transMat[3] *
                                glm::inverse(glm::translate(glm::mat4(1.0f), Position[3] - Position[7])) *
                                rotateMat[7] *
                                glm::translate(glm::mat4(1.0f), Position[3] - Position[7]) *
                                rotateMat[3];

    modelMat[Idx("left_thigh")] = modelMat[3] *
                                  glm::translate(glm::mat4(1.0f), Position[4] - Position[3]) *
                                  rotateMat[4];

    modelMat[Idx("left_calf")] = modelMat[4] *
                                 glm::translate(glm::mat4(1.0f), Position[5] - Position[4]) *
                                 rotateMat[5];
    modelMat[Idx("left_feet")] = modelMat[5] *
                                 glm::translate(glm::mat4(1.0f), Position[6] - Position[5]) *
                                 rotateMat[6];

    modelMat[Idx("right_leg")] = transMat[12] *
                                 glm::inverse(glm::translate(glm::mat4(1.0f), Position[12] - Position[7])) *
                                 rotateMat[7] *
                                 glm::translate(glm::mat4(1.0f), Position[12] - Position[7]) *
                                 rotateMat[12];

    modelMat[Idx("right_thigh")] = modelMat[12] *
                                   glm::translate(glm::mat4(1.0f), Position[11] - Position[12]) *
                                   rotateMat[11];

    modelMat[Idx("right_calf")] = modelMat[11] *
                                  glm::translate(glm::mat4(1.0f), Position[10] - Position[11]) *
                                  rotateMat[10];
    modelMat[Idx("right_feet")] = modelMat[10] *
                                  glm::translate(glm::mat4(1.0f), Position[9] - Position[10]) *
                                  rotateMat[9];
}