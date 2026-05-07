#pragma once
#include "Robot.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_internal.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>

class ImGui_window
{
public:
	ImGui_window(GLFWwindow *window);

	ImVec4 bgcolor = ImVec4(0.82f, 0.82f, 0.82f, 1.0f);
	ImVec4 lightcolor = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
	ImVec4 objcolor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

	bool isOpenedCoordinate = false;

	float TextSize = 1.0f;

	int width;
	int height;

	glm::vec3 lightColor;
	glm::vec3 ambientColor;
	glm::vec3 objectColor;

	void Init();
	void Draw();
	void Close();

	void mainWindow(int width, int height);
	void controlWindow(Robot *robot);
	void loadingWindow(int num_loaded, float progress, std::vector<std::string> partsName);
	void roateDataWindow(Robot *robot);
	void MenuBar();
	void Hint();
	void InputRotateData(Robot *robot);

	void SetResolutionList(int max_width, int max_height);

private:
	bool isAdvancedSetting = false;
	bool isFullScreen = false;

	bool isOpenedLoadingWindow = true;
	bool isOpenedSettingWindow = true;
	bool isOpenedControlWindow = true;
	bool isOpenedRotationDataWindow = true;
	bool isOpenedHintWindow = true;
	bool isInputRotateData = true;
	int radioBtn = -1;

	char ConvertRange_char[2][4];
	char RotateRange_char[2][4];

	int ConvertRange[2];
	float RotateRange[2];

	int max_width;
	int max_height;

	int resolutionListLength;

	int SelectedResolution;
	int SelectableResolution;
	std::vector<int> Width_list;
	std::vector<int> Height_list;
	std::vector<std::string> WidthXHeight;

	float Radian2Deg(float Radian);
	float Deg2Radian(float Degree);
};
