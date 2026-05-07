#define STB_IMAGE_IMPLEMENTATION
#pragma comment(linker, "/subsystem:\"windows\" /entry:\"mainCRTStartup\"")
//#define GLEW_STATIC

#include "ImGui_window.h"
#include "Camera.h"
#include "Model.h"
#include "Robot.h"
#include "Coordinate.h"

// sfml and opengl
#include <GL/glew.h>
#include <GLFW/glfw3.h>

//opengl matrix calculate
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <thread>
#include <iostream>
#include <direct.h>

void error_callback(int error, const char *description);
void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);
void window_size_callback(GLFWwindow *window, int width, int height);
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);

bool isRightMousePressed;
double MouseScrollY;
bool isSpaceKeyPressed;

int main()
{

	GLint WIDTH = 1280, HEIGHT = 720;

#pragma region Init window
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Robot Control System", NULL, NULL);

	if (window == nullptr)
	{
		printf("Failed to create window.");
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glEnable(GL_DEPTH_TEST);
#pragma endregion

#pragma region Init glew
	glewExperimental = GL_TRUE;

	if (GLEW_OK != glewInit())
	{
		std::cout << "fail to initialize glew" << std::endl;
		return EXIT_FAILURE;
	}
#pragma endregion

#pragma region Callback
	glfwSetErrorCallback(error_callback);
	glfwSetKeyCallback(window, key_callback);
	glfwSetWindowSizeCallback(window, window_size_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetScrollCallback(window, scroll_callback);
#pragma endregion

#pragma region Init ImGui
	ImGui_window ImGuiWin(window);

	int count;
	const GLFWvidmode *modes = glfwGetVideoModes(glfwGetPrimaryMonitor(), &count);
	ImGuiWin.SetResolutionList(modes[count - 1].width, modes[count - 1].height);

#pragma endregion

#pragma region Init Camera
	Camera camera(glm::vec3(0, 0, 1.0f), glm::radians(0.0f), glm::radians(90.0f), glm::vec3(0, 1.0f, 0));
#pragma endregion

#pragma region Init RobotData
	Robot *robot = new Robot();
#pragma endregion

#pragma region Init Model
	char *cwd = _getcwd(0, 0);
	std::string modelPath(cwd);
	modelPath.append("/model_Robot/");
	Model model(modelPath, robot->partsNames, WIDTH, HEIGHT);
	std::thread parts_thrd(&Model::Init_parts, &model, robot->partsNames);
#pragma endregion

#pragma region Init Coordinate
	Coordinate coordinate(1, WIDTH, HEIGHT);
#pragma endregion

	bool isFirstLoop = true;
	bool isFirstInitShader = true;

	struct Position
	{
		double x;
		double y;
	};

	Position MousePos;
	Position last_MousePos;
	int width, height;

	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();

		glfwGetCursorPos(window, &MousePos.x, &MousePos.y);
		glfwGetFramebufferSize(window, &width, &height);

		if (isSpaceKeyPressed)
		{
			camera.Init();
			isSpaceKeyPressed = false;
		}

		//TODO list
		// fix camera
		// add rotation three axis in left corner
		// add grid or not

		if (isRightMousePressed)
		{
			camera.isSettedScrollDir = false;

			camera.ProcessRotation(MousePos.x - last_MousePos.x, -(MousePos.y - last_MousePos.y));
		}

		if (MouseScrollY)
		{
			//Mouse position normalize from -1 to 1
			//opengGL window y-axis(down side) is positive, so we mulitiple -1 in y direction
			camera.ProcessMovement(MouseScrollY, 2 * MousePos.x / width - 1, -1 * (2 * MousePos.y / height - 1));

			MouseScrollY = 0;
		}

		ImGuiWin.Init();
		ImGuiWin.mainWindow(width, height);
		ImGuiWin.controlWindow(robot);
		ImGuiWin.roateDataWindow(robot);
		ImGuiWin.MenuBar();
		ImGuiWin.Hint();
		ImGuiWin.InputRotateData(robot);

		model.lightColor = ImGuiWin.lightColor;
		model.ambientColor = ImGuiWin.ambientColor;
		model.objectColor = ImGuiWin.objectColor;

		glClearColor(ImGuiWin.bgcolor.x, ImGuiWin.bgcolor.y, ImGuiWin.bgcolor.z, ImGuiWin.bgcolor.w);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		if (WIDTH != ImGuiWin.width || HEIGHT != ImGuiWin.height)
		{
			WIDTH = ImGuiWin.width;
			HEIGHT = ImGuiWin.height;

			glViewport(0, 0, WIDTH, HEIGHT);
			glfwSetWindowSize(window, WIDTH, HEIGHT);
		}

		model.viewMat = camera.GetViewMatrix();
		coordinate.viewMat = camera.GetViewMatrix();

		robot->updateMatrix();
		ImGuiWin.loadingWindow(model.loadedModel, model.progress, robot->partsNames);
		if (!model.isFirstloadPartsData)
		{
			if (isFirstInitShader)
			{
				model.setupMesh_fromloadingModel();
				isFirstInitShader = false;
			}

			for (int i = 0; i < model.totalDrawParts; i++)
				model.ModelDraw(i, robot->modelMat[i]);
		}

		if (ImGuiWin.isOpenedCoordinate)
			coordinate.Draw();

		ImGuiWin.Draw();
		glfwSwapBuffers(window);

		last_MousePos.x = MousePos.x;
		last_MousePos.y = MousePos.y;
	}

	ImGuiWin.Close();

	if (parts_thrd.joinable())
		parts_thrd.join();

	glfwDestroyWindow(window);
	glfwTerminate();

	return EXIT_SUCCESS;
}

void error_callback(int error, const char *description)
{
	fprintf(stderr, "Error: %s\n", description);
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GLFW_TRUE);

	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
		isSpaceKeyPressed = true;
}
void window_size_callback(GLFWwindow *window, int width, int height)
{
	glfwGetWindowSize(window, &width, &height);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
		isRightMousePressed = true;
	else
		isRightMousePressed = false;
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
	MouseScrollY = yoffset;
}