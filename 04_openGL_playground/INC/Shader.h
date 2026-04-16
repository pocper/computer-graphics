#pragma once
#include <string>
#include "glm.hpp"
#include "gtc/matrix_transform.hpp"
#include "gtc/type_ptr.hpp"

class Shader
{
public:
    Shader(const char *vertexPath, const char *fragmentPath);
    std::string vertexString;
    std::string fragmentString;
    const char *vertexSource;
    const char *fragmentSource;
    unsigned int ID; //Shader Program ID

    enum Slot
    {
        DIFFUSE,
        SPECULAR
    };

    void use();
    void setUniform3f(const char *paraNameString, glm::vec3 param);
    void setUniform1f(const char *paraNameString, float param);
    void setUniform1i(const char *paraNameString, int slot);

private:
    void checkCompileErrors(unsigned int ID, std::string type);
};
