#pragma once

#include "Shader.h"
#include "Light.h"
#include "Camera.h"
#include "loadingModel.h"
#include "mesh.h"
#include "Robot.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <vector>
#include <string>
#include <algorithm>
#include <thread>

class Model
{
public:
	//Constructor
	Model(const std::string &_modelPath, const std::vector<std::string> partsNames, const int width, const int height);
	~Model();

	//Variables
	glm::mat4 viewMat;
	glm::mat4 projMat;

	int totalDrawParts;

	glm::vec3 lightColor;
	glm::vec3 ambientColor;
	glm::vec3 objectColor;

	//Function
	void ModelDraw(int num_DOF, glm::mat4 modelMat);

	void Init_parts(std::vector<std::string> partsNames);
	bool isFirstloadPartsData = true;
	void setupMesh_fromloadingModel();
	int loadedModel = 0;
	float progress;

private:
	std::vector<Shader *> partShader;
	std::vector<loadingModel *> parts;

	Light *myLight;
	std::string modelPath;

	const int WIDTH;
	const int HEIGHT;

	glm::vec3 cameraPos;

	//Initiate Function
	void Init_MVP();
	void Init_Light();
	void Init_partShader();
};
