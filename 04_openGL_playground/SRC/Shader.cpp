#include <iostream>
#include <fstream>
#include <sstream>
#include "Shader.h"

#define GLEW_STATIC
#include "glad/gl.h"
#include "GLFW/glfw3.h"
using namespace std;

Shader::Shader(const char *vertexPath, const char *fragmentPath)
{
    if(vertexPath==nullptr || fragmentPath==nullptr) {
        printf("path is NULL!\n");
        throw runtime_error("Shader path is null");
    }
    string vCode, fCode;
    ifstream vertexFile, fragmentFile;
    vertexFile.exceptions(ifstream::failbit | ifstream::badbit);
    fragmentFile.exceptions(ifstream::failbit | ifstream::badbit);
    
    try
    {
        vertexFile.open(vertexPath);
        fragmentFile.open(fragmentPath);
        
        if (!vertexFile.is_open() || !fragmentFile.is_open())
        {
            throw exception();
        }

        stringstream vertexSStream, fragmentSStream;
        vertexSStream << vertexFile.rdbuf();
        fragmentSStream << fragmentFile.rdbuf();

        vertexFile.close();
        fragmentFile.close();

        vertexString = vertexSStream.str();
        fragmentString = fragmentSStream.str();
    }
    catch (const std::exception &e)
    {
        printf("ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: %s\n", e.what());
        return;
    }

    vertexSource = vertexString.c_str();
    fragmentSource = fragmentString.c_str();

    unsigned int vertex, fragment;

    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vertexSource, NULL);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fragmentSource, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");
    
    ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);
    checkCompileErrors(ID, "PROGRAM");
    
    glDeleteShader(vertex);
    glDeleteShader(fragment);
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
            glGetShaderInfoLog(ID, 512, NULL, infoLog);
            cout << "Shader Compile Error:" << infoLog << endl;
        }
    }
    else
    {
        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(ID, 512, NULL, infoLog);
            cout << "Program Linking Error:" << infoLog << endl;
        }
    }
}

void Shader::setUniform3f(const char *paraNameString, glm::vec3 param)
{
    glUniform3f(glGetUniformLocation(ID, paraNameString), param.x, param.y, param.z);
}

void Shader::setUniform1f(const char *paraNameString, float param)
{
    glUniform1f(glGetUniformLocation(ID, paraNameString), param);
}

void Shader::setUniform1i(const char *paraNameString, int slot)
{
    glUniform1i(glGetUniformLocation(ID, paraNameString), slot);
}