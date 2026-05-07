#include "Shader.h"
#include <GL/glew.h>

#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;
Shader::Shader(const char *vertexPath, const char *fragmentPath)
{
	ifstream vertexFile;
	ifstream fragmentFile;

	stringstream vertexSStream;
	stringstream fragmentSStream;
	std::cout << "vertexPath=" << std::endl;
	std::cout << vertexPath << std::endl;
	vertexFile.open(vertexPath);
	fragmentFile.open(fragmentPath);

	//error in file that file fail read
	/*vertexFile.exceptions(ifstream::failbit | ifstream::badbit);
	fragmentFile.exceptions(ifstream::failbit | ifstream::badbit);*/

	try
	{
		if (!vertexFile.is_open() || !fragmentFile.is_open())
		{
			throw exception("open File error");
		}

		vertexSStream << vertexFile.rdbuf();
		fragmentSStream << fragmentFile.rdbuf();

		vertexString = vertexSStream.str();
		fragmentString = fragmentSStream.str();

		vertexSource = vertexString.c_str();
		fragmentSource = fragmentString.c_str();

		unsigned int vertex, fragment;

		//Create Vertex Shader
		vertex = glCreateShader(GL_VERTEX_SHADER);		//Create vertex Shader and assign index to variables.
		glShaderSource(vertex, 1, &vertexSource, NULL); //from code to binary
		glCompileShader(vertex);						//Compile VetexShader
		checkCompileErrors(vertex, "VERTEX");

		//Create Fragment Shader
		fragment = glCreateShader(GL_FRAGMENT_SHADER);		//Create fragment Shader and assign index to variables.
		glShaderSource(fragment, 1, &fragmentSource, NULL); //from code to binary
		glCompileShader(fragment);							//Compile FragmentShader
		checkCompileErrors(fragment, "FRAGMENT");

		//link vertex and fragment in a pinepine
		ID = glCreateProgram();
		glAttachShader(ID, vertex);
		glAttachShader(ID, fragment);
		glLinkProgram(ID);
		checkCompileErrors(ID, "PROGRAM");

		//Once program is compile, shader didn't work
		glDeleteShader(vertex);
		glDeleteShader(fragment);
	}
	catch (const std::exception &ex)
	{
		printf(ex.what());
	}
}

void Shader::use()
{
	glUseProgram(ID);
}

void Shader::checkCompileErrors(unsigned int ID, std::string type)
{
	int success;
	char infoLog[512];

	if (type != "PROGRAM")
	{
		glGetShaderiv(ID, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(ID, sizeof(infoLog), NULL, infoLog);
			printf("Shader compile Error:\n");
			printf("%s\n", infoLog);
		}
	}
	else
	{
		glGetProgramiv(ID, GL_LINK_STATUS, &success);
		if (!success)
		{
			glGetProgramInfoLog(ID, sizeof(infoLog), NULL, infoLog);
			printf("Shader linking Error:\n");
			printf("%s\n", infoLog);
		}
	}
}

void Shader::SetUniform3f(const char* paramNameString, glm::vec3 param)
{
	glUniform3f(glGetUniformLocation(ID, paramNameString), param.x, param.y, param.z);
}

void Shader::SetUniform1f(const char* paramNameString, float param)
{
	glUniform1f(glGetUniformLocation(ID, paramNameString), param);
}
