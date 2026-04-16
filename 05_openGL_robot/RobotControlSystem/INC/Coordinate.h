#pragma once

#include "Shader.h"

#include <GL/glew.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <vector>

class Coordinate
{
public:
	Coordinate(int CoordLength, const int width, const int height);
	~Coordinate();
	
	void Draw();

	glm::mat4 modelMat;
	glm::mat4 viewMat;
	glm::mat4 projMat;

private:
	Shader *CoordShader;
	unsigned int VAO, VBO;

	int CoordLength;
	float vertices[36];
	int indices[6];

	const int WIDTH;
	const int HEIGHT;

	void Init_vertices();
	void Init_shader();
	void Init_MVP();
};
