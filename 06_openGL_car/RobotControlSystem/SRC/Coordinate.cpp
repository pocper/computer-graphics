#include "Coordinate.h"

Coordinate::Coordinate(int coordLength, const int width, const int height) : CoordLength(coordLength), WIDTH(width), HEIGHT(height)
{
	CoordShader = new Shader("./Shader/coord.vert", "./Shader/coord.frag");

	Init_vertices();
	Init_shader();
	Init_MVP();
}

Coordinate::~Coordinate()
{
	delete CoordShader;
}

void Coordinate::Init_MVP()
{
	modelMat = glm::mat4(1.0f);
	projMat = glm::perspective(glm::radians(45.0f), (float)WIDTH / HEIGHT, 0.1f, 100.0f);
}

void Coordinate::Init_vertices()
{
	float temp_vertices[] =
		{
			//--Vertices--        --color--
			0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
			1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

			0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

			0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
			0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};

	for (int i = 0; i < sizeof(vertices) / sizeof(float); i++)
		vertices[i] = temp_vertices[i];
}

void Coordinate::Init_shader()
{
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//vertices
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);

	//color
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
}

void Coordinate::Draw()
{
	CoordShader->use();

	glUniformMatrix4fv(glGetUniformLocation(CoordShader->ID, "modelMat"), 1, GL_FALSE, glm::value_ptr(modelMat));
	glUniformMatrix4fv(glGetUniformLocation(CoordShader->ID, "viewMat"), 1, GL_FALSE, glm::value_ptr(viewMat));
	glUniformMatrix4fv(glGetUniformLocation(CoordShader->ID, "projMat"), 1, GL_FALSE, glm::value_ptr(projMat));

	glBindVertexArray(VAO);
	glDrawArrays(GL_LINES, 0, sizeof(indices) / sizeof(int));

	glBindVertexArray(0);

	// glDisableVertexAttribArray(0);
	// glDisableVertexAttribArray(1);
}