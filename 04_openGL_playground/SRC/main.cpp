#include <iostream>
#include <cmath>

#define GLEW_STATIC
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "glm.hpp"
#include "gtc/matrix_transform.hpp"
#include "gtc/type_ptr.hpp"

#include "Shader.h"
#include "Camera.h"
#include "Material.h"
#include "LightDirectional.h"

#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

void processInput(GLFWwindow *);
void mouse_callback(GLFWwindow *window, double xPos, double yPos);
unsigned int LoadImageToGPU(const char *filename, GLint internalFormat, GLenum format, int textureSlot);

// float vertices[] = {
//     //  ----位置----   ----顏色----  ----紋理座標----
//     0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,   // 右上
//     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // 右下
//     -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // 左下
//     -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f   // 左上
// };

float vertices[] = {
    // positions          // normals           // texture coords
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};

unsigned int indices[] = { //零起始
    0, 1, 2,
    2, 3, 0};

glm::vec3 cubePositions[] = {
    glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(2.0f, 5.0f, -15.0f),
    glm::vec3(-1.5f, -2.2f, -2.5f),
    glm::vec3(-3.8f, -2.0f, -12.3f),
    glm::vec3(2.4f, -0.4f, -3.5f),
    glm::vec3(-1.7f, 3.0f, -7.5f),
    glm::vec3(1.3f, -2.0f, -2.5f),
    glm::vec3(1.5f, 2.0f, -2.5f),
    glm::vec3(1.5f, 0.2f, -1.5f),
    glm::vec3(-1.3f, 1.0f, -1.5f)};

float lastX;
float lastY;
bool firstMouse = true;

// #pragma region Light Declare
// LightDirectional light = LightDirectional(glm::vec3(10.0f, 10.0f, -5.0f), glm::vec3(glm::radians(45.0f), glm::radians(45.0f), 0));
// #pragma endregion

// #pragma region Camera Declare
//Instantiate Camera class
Camera camera(glm::vec3(0, 0, 3.0f), glm::radians(-15.0f), glm::radians(180.0f), glm::vec3(0, 1.0f, 0));
// #pragma endregion

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //open GLFW window
    GLFWwindow *window = glfwCreateWindow(800, 600, "My openGL", NULL, NULL);
    if (window == NULL)
    {
        printf("Failed to create window.");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);
    
    //Init GLAD
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        printf("Init GLEW failed.");
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glEnable(GL_DEPTH_TEST);
    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_FRONT);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // #pragma region Init Shader Program
    Shader *myShader = new Shader("./shaders/vertexSource.vert", "./shaders/fragmentSource.frag");
    // #pragma endregion

    // #pragma region Init Material
    Material *myMaterial = new Material(myShader,
                                        LoadImageToGPU("./image/container2.png", GL_RGBA, GL_RGBA, Shader::DIFFUSE),
                                        LoadImageToGPU("./image/container2_specular.png", GL_RGBA, GL_RGBA, Shader::SPECULAR),
                                        glm::vec3(1.0f, 1.0f, 1.0f),
                                        32.0f);
    // #pragma endregion

    LightDirectional light = LightDirectional(glm::vec3(10.0f, 10.0f, -5.0f), glm::vec3(glm::radians(45.0f), 0, 0), glm::vec3(1.0f, 1.0f, 1.0f));

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // unsigned int EBO;
    // glGenBuffers(1, &EBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0); //position
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float))); //uv-coordinate
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float))); //uv-coordinate
    glEnableVertexAttribArray(2);

    // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float))); //color
    // glEnableVertexAttribArray(1);

    // unsigned int TexBufferA;
    // glGenTextures(1, &TexBufferA);
    // glBindTexture(GL_TEXTURE_2D, TexBufferA);

    // int width, height, nrChannel;
    // stbi_set_flip_vertically_on_load(true);
    // unsigned char *data1 = stbi_load("container2.png", &width, &height, &nrChannel, 0);
    // if (data1)
    // {
    //   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data1);
    //   glGenerateMipmap(GL_TEXTURE_2D);
    // }
    // else
    // {
    //   printf("load image failed\n");
    // }
    // stbi_image_free(data1);

    // unsigned int TexBufferB;
    // glGenTextures(1, &TexBufferB);
    // glBindTexture(GL_TEXTURE_2D, TexBufferB);
    // unsigned char *data2 = stbi_load("awesomeface.png", &width, &height, &nrChannel, 0);
    // if (data2)
    // {
    //   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data2);
    //   glGenerateMipmap(GL_TEXTURE_2D);
    // }
    // else
    // {
    //   printf("load image failed\n");
    // }
    // stbi_image_free(data2);

    //calculate our transformation matrix here.
    // trans = glm::translate(trans, glm::vec3(-0.01f, 0, 0));
    // trans = glm::rotate(trans, glm::radians(45.0f), glm::vec3(0, 0, 1.0f));
    // trans = glm::scale(trans, glm::vec3(2.0f, 2.0f, 2.0f));
    // trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0, 0, 1.0f));
    // trans = glm::scale(trans, glm::vec3(0.5f, 0.5f, 0.5f));
    glm::mat4 modelMat;
    // modelMat = glm::rotate(modelMat, glm::radians(-75.0f), glm::vec3(1.0f, 0, 0));
    // modelMat = glm::rotate(modelMat, glm::radians(-25.0f), glm::vec3(0, 1.0f, 0));
    // modelMat = glm::rotate(modelMat, glm::radians(-25.0f), glm::vec3(0, 0, 1.0f));
    glm::mat4 viewMat = glm::mat4(1.0f);
    viewMat = glm::translate(viewMat, glm::vec3(0, 0, -3.0f));
    viewMat = camera.GetViewMatrix();
    glm::mat4 projMat = glm::mat4(1.0f);
    projMat = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    myShader->use();
    // glUniform1i(glGetUniformLocation(myShader->ID, "ourTexture"), 0);
    // glUniform1i(glGetUniformLocation(myShader->ID, "ourFace"), 1);

    while (!glfwWindowShouldClose(window))
    {
        //input
        processInput(window);

        //rendering color
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, myMaterial->diffuse);

        glActiveTexture(GL_TEXTURE0 + 1);
        glBindTexture(GL_TEXTURE_2D, myMaterial->specular);

        viewMat = camera.GetViewMatrix();

        for (int i = 0; i < 10; i++)
        {
            glm::mat4 modelMat2 = glm::mat4(1.0f);
            modelMat2 = glm::translate(modelMat2, cubePositions[i]);

            myShader->use();
            glBindVertexArray(VAO);
            glUniformMatrix4fv(glGetUniformLocation(myShader->ID, "modelMat"), 1, GL_FALSE, glm::value_ptr(modelMat2));
            glUniformMatrix4fv(glGetUniformLocation(myShader->ID, "viewMat"), 1, GL_FALSE, glm::value_ptr(viewMat));
            glUniformMatrix4fv(glGetUniformLocation(myShader->ID, "projMat"), 1, GL_FALSE, glm::value_ptr(projMat));
            // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            glUniform3f(glGetUniformLocation(myShader->ID, "objColor"), 1.0f, 1.0f, 1.0f);
            glUniform3f(glGetUniformLocation(myShader->ID, "ambientColor"), 0.1f, 0.1f, 0.1f);
            glUniform3f(glGetUniformLocation(myShader->ID, "lightPos"), light.position.x, light.position.y, light.position.z);
            glUniform3f(glGetUniformLocation(myShader->ID, "lightColor"), light.color.x, light.color.y, light.color.z); //light color
            glUniform3f(glGetUniformLocation(myShader->ID, "lightDir"), light.direction.x, light.direction.y, light.direction.z);
            glUniform3f(glGetUniformLocation(myShader->ID, "cameraPos"), camera.Position.x, camera.Position.y, camera.Position.z);
            myMaterial->shader->setUniform3f("material.ambient", myMaterial->ambient);
            myMaterial->shader->setUniform1i("material.diffuse", Shader::DIFFUSE);
            myMaterial->shader->setUniform1i("material.specular", Shader::SPECULAR);
            myMaterial->shader->setUniform1f("material.shininess", myMaterial->shininess);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        //swap the buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
        camera.UpdateCameraPos();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
  {
    glfwSetWindowShouldClose(window, true);
  }

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
  {
    camera.speedZ = 0.1f;
  }
  else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
  {
    camera.speedZ = -0.1f;
  }
  else
  {
    camera.speedZ = 0;
  }

  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
  {
    camera.speedX = 0.1f;
  }
  else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
  {
    camera.speedX = -0.1f;
  }
  else
  {
    camera.speedX = 0;
  }

  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
  {
    camera.speedY = 0.1f;
  }
  else if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
  {
    camera.speedY = -0.1f;
  }
  else
  {
    camera.speedY = 0;
  }
}

void mouse_callback(GLFWwindow *window, double xPos, double yPos)
{
  if (firstMouse == true)
  {
    lastX = xPos;
    lastY = yPos;
    firstMouse = false;
  }
  float deltaX, deltaY;
  deltaX = xPos - lastX;
  deltaY = yPos - lastY;

  lastX = xPos;
  lastY = yPos;
  camera.ProcessMouseMovement(deltaX, deltaY);
  // printf("%f\n", deltaX);
}

unsigned int LoadImageToGPU(const char *filename, GLint internalFormat, GLenum format, int textureSlot)
{
  unsigned int TexBuffer;
  glGenTextures(1, &TexBuffer);
  glActiveTexture(GL_TEXTURE0 + textureSlot);
  glBindTexture(GL_TEXTURE_2D, TexBuffer);

  int width, height, nrChannel;
  stbi_set_flip_vertically_on_load(true);
  unsigned char *data = stbi_load(filename, &width, &height, &nrChannel, 0);

  if (data)
  {
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  else
  {
    printf("load image failed.\n");
  }
  stbi_image_free(data);
  return TexBuffer;
}