#include "Model.h"

Model::Model(const std::string &_modelPath, const std::vector<std::string> partsNames, const int width, const int height) : modelPath(_modelPath),
																															WIDTH(width),
																															HEIGHT(height)
{
	totalDrawParts = DOF + 1;
	Init_MVP();
	Init_Light();
	Init_partShader();
	parts.resize(totalDrawParts);
}

Model::~Model()
{
	for (Shader *p : partShader)
		delete p;
	partShader.clear();

	for (loadingModel *p : parts)
		delete p;
	parts.clear();

	delete myLight;
}

void Model::Init_MVP()
{
	projMat = glm::perspective(glm::radians(45.0f), (float)WIDTH / HEIGHT, 0.1f, 100.0f);
}

void Model::Init_Light()
{
	myLight = new Light(glm::vec3(0.1f),
							  glm::vec3(0.1f),
							  glm::vec3(0.5f),
							  32.0f);
}

void Model::Init_parts(std::vector<std::string> partsNames)
{
	for (int i = 0; i < totalDrawParts; i++)
	{
		try
		{
			parts[i] = new loadingModel(modelPath + partsNames[i] + ".obj");
			loadedModel++;
			progress = static_cast<float>(loadedModel) / totalDrawParts;
		}
		catch (exception &e)
		{
			std::cout << e.what();
		}
	}
	isFirstloadPartsData = false;
}

void Model::Init_partShader()
{
	partShader.resize(totalDrawParts);
	for (int i = 0; i < totalDrawParts; i++)
		partShader[i] = new Shader("./Shader/parts.vert", "./Shader/parts.frag");
}

void Model::setupMesh_fromloadingModel()
{
	for (int i = 0; i < totalDrawParts; i++)
		parts[i]->setupMesh_fromMesh(totalDrawParts);
}

void Model::ModelDraw(int num_DOF, glm::mat4 modelMat)
{
	partShader[num_DOF]->use();

	glUniformBlockBinding(partShader[num_DOF]->ID, glGetUniformBlockIndex(partShader[num_DOF]->ID, "Light"), 0);

	glUniformMatrix4fv(glGetUniformLocation(partShader[num_DOF]->ID, "modelMat"), 1, GL_FALSE, glm::value_ptr(modelMat));
	glUniformMatrix4fv(glGetUniformLocation(partShader[num_DOF]->ID, "viewMat"), 1, GL_FALSE, glm::value_ptr(viewMat));
	glUniformMatrix4fv(glGetUniformLocation(partShader[num_DOF]->ID, "projMat"), 1, GL_FALSE, glm::value_ptr(projMat));

	//Light parameter
	glUniform3f(glGetUniformLocation(partShader[num_DOF]->ID, "lightPos"), 0.0f, 0.0f, 5.0f);
	glUniform3f(glGetUniformLocation(partShader[num_DOF]->ID, "cameraPos"), cameraPos.x, cameraPos.y, cameraPos.z);

	//Color
	glUniform3f(glGetUniformLocation(partShader[num_DOF]->ID, "objectColor"), objectColor.r, objectColor.g, objectColor.b);
	glUniform3f(glGetUniformLocation(partShader[num_DOF]->ID, "ambientColor"), ambientColor.r, ambientColor.g, ambientColor.b);
	glUniform3f(glGetUniformLocation(partShader[num_DOF]->ID, "lightColor"), lightColor.r, lightColor.g, lightColor.b);

	partShader[num_DOF]->SetUniform3f("light.ambient", myLight->ambient);
	partShader[num_DOF]->SetUniform3f("light.diffuse", myLight->diffuse);
	partShader[num_DOF]->SetUniform3f("light.specular", myLight->specular);
	partShader[num_DOF]->SetUniform1f("light.shininess", myLight->shininess);

	parts[num_DOF]->Draw(*(partShader[num_DOF]));
}