#include "ImGui_window.h"

ImGui_window::ImGui_window(GLFWwindow *window)
{
	ImGui::CreateContext();
	ImGui::StyleColorsDark();

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
}

void ImGui_window::Init()
{
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	objectColor = glm::vec3(objcolor.x, objcolor.y, objcolor.z);
	lightColor = glm::vec3(lightcolor.x, lightcolor.y, lightcolor.z);
	ambientColor = glm::vec3(bgcolor.x, bgcolor.y, bgcolor.z);
}

void ImGui_window::SetResolutionList(int _max_width, int _max_height)
{
	max_width = _max_width;
	max_height = _max_height;
	resolutionListLength = 8;

	Width_list.resize(resolutionListLength);
	Height_list.resize(resolutionListLength);

	Width_list = {3840, 2560, 1920, 1440, 1360, 1280, 1024, 800};
	Height_list = {2160, 1440, 1080, 900, 768, 720, 768, 600};

	for (int i = 0; i < resolutionListLength; i++)
	{
		if (Width_list[i] <= max_width && Height_list[i] <= max_height)
			SelectableResolution++;
	}

	WidthXHeight.resize(SelectableResolution);

	SelectedResolution = 1;

	width = Width_list[SelectedResolution];
	height = Height_list[SelectedResolution];

	std::stringstream WxH_string;

	for (int i = 0; i < SelectableResolution; i++)
	{
		WxH_string << Width_list[i] << " x " << Height_list[i];
		WidthXHeight[i] = WxH_string.str();
		WxH_string.str("");
	}
}

void ImGui_window::mainWindow(int _width, int _height)
{
	if (isOpenedSettingWindow)
	{
		if (ImGui::Begin("Setting panel", &isOpenedSettingWindow))
		{
			ImGui::SetWindowFontScale(TextSize);
			ImGui::Dummy(ImVec2(0.0f, 20.0f));

			char tempConvertRange_char[2][4] = {"-81", "81"};
			char tempRotateRange_char[2][4] = {"-45", "45"};

			if (ImGui::BeginTabBar("Tabs"))
			{
				if (ImGui::BeginTabItem("window"))
				{
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
					ImGui::Checkbox("##FullScreen", &isFullScreen);
					ImGui::SameLine();
					ImGui::Text("Full Screen");

					ImGui::Checkbox("##isOpenedCoordinate", &isOpenedCoordinate);
					ImGui::SameLine();
					ImGui::Text("Open Coordinate");

					ImGui::Dummy(ImVec2(0.0f, 20.0f));

					ImGui::Text("Resolution:");
					if (ImGui::BeginCombo("##Resolution", WidthXHeight[SelectedResolution].c_str()))
					{
						for (int i = 0; i < SelectableResolution; i++)
						{
							bool isSelected = (SelectedResolution == i);
							if (ImGui::Selectable(WidthXHeight[i].c_str(), isSelected))
							{
								SelectedResolution = i;
							}

							if (isSelected)
								ImGui::SetItemDefaultFocus();
						}
						ImGui::EndCombo();
					}

					if (isFullScreen)
						SelectedResolution = 0;

					width = Width_list[SelectedResolution];
					height = Height_list[SelectedResolution];

					ImGui::Text("Screen : %d x %d", max_width, max_height);
					ImGui::Text("Window : %d x %d", _width, _height);
					ImGui::Dummy(ImVec2(0.0f, 20.0f));

					ImGui::Text("TextSize:");
					ImGui::SliderFloat("##textsize,", &TextSize, 0.5, 3, "%.1f");

					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Robot"))
				{
					ImGui::Text("Choose Mode:");
					ImGui::RadioButton("Armature", &radioBtn, 0);
					ImGui::RadioButton("Object", &radioBtn, 1);
					ImGui::Dummy(ImVec2(0.0f, 20.0f));

					ImGui::Text("Motor Range:%3s~%3s", ConvertRange_char[0], ConvertRange_char[1]);
					ImGui::Text("Motor Rotate Range:%3s~%3s", RotateRange_char[0], RotateRange_char[1]);

					ImGui::Dummy(ImVec2(0.0f, 20.0f));
					ImGui::Checkbox("Advanced Setting", &isAdvancedSetting);

					if (isAdvancedSetting)
					{
						ImGui::Dummy(ImVec2(0.0f, 20.0f));
						ImGui::Text("Reset Range:");
						ImGui::PushItemWidth(75.0f);
						ImGui::SameLine();
						ImGui::InputText("##ConvertLowerRange", tempConvertRange_char[0], sizeof(tempConvertRange_char[0]));
						ImGui::SameLine();
						ImGui::Text("~");
						ImGui::SameLine();
						ImGui::InputText("##ConvertUpperRange", tempConvertRange_char[1], sizeof(tempConvertRange_char[1]));

						ImGui::Dummy(ImVec2(0.0f, 20.0f));
						ImGui::Text("Reset Rotate Range:");
						ImGui::PushItemWidth(75.0f);
						ImGui::SameLine();
						ImGui::InputText("##RotateLowerRange", tempRotateRange_char[0], sizeof(tempRotateRange_char[0]));
						ImGui::SameLine();
						ImGui::Text("~");
						ImGui::SameLine();
						ImGui::InputText("##RotateUpperRange", tempRotateRange_char[1], sizeof(tempRotateRange_char[1]));
					}

					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Color"))
				{
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
					ImGui::Text("Background Color:");
					ImGui::ColorEdit3("##bgColor", (float *)&bgcolor);

					ImGui::Dummy(ImVec2(0.0f, 20.0f));
					ImGui::Text("Light Color:");
					ImGui::ColorEdit3("##LightColor", (float *)&lightcolor);
					lightColor = glm::vec3(lightcolor.x, lightcolor.y, lightcolor.z);

					ImGui::Dummy(ImVec2(0.0f, 20.0f));
					ImGui::Text("Robot Color:");
					ImGui::ColorEdit3("##objColor", (float *)&objcolor);
					objectColor = glm::vec3(objcolor.x, objcolor.y, objcolor.z);

					ambientColor = glm::vec3(bgcolor.x, bgcolor.y, bgcolor.z);

					ImGui::EndTabItem();
				}
				ImGui::EndTabBar();
			}

			for (int i = 0; i < sizeof(ConvertRange_char) / sizeof(ConvertRange_char[0]); i++)
			{
				ConvertRange[i] = atoi(tempConvertRange_char[i]);
				if (abs(ConvertRange[i]) < 100)
					strcpy_s(ConvertRange_char[i], tempConvertRange_char[i]);
				else
				{
					if (i == 0)
						strcpy_s(ConvertRange_char[0], "-81");
					else
						strcpy_s(ConvertRange_char[1], "81");
				}
			}

			for (int i = 0; i < sizeof(RotateRange_char) / sizeof(RotateRange_char[0]); i++)
			{
				RotateRange[i] = static_cast<float>(atof(tempRotateRange_char[i]));
				if (abs(ConvertRange[i]) < 100)
					strcpy_s(RotateRange_char[i], tempRotateRange_char[i]);
				else
				{
					if (i == 0)
						strcpy_s(RotateRange_char[0], "-45");
					else
						strcpy_s(RotateRange_char[1], "45");
				}
			}
		}
		ImGui::End();
	}
}

void ImGui_window::controlWindow(Robot *robot)
{
	if (isOpenedControlWindow)
	{
		if (ImGui::Begin("Control panel", &isOpenedControlWindow))
		{
			ImGui::SetWindowFontScale(TextSize);
			ImGui::Dummy(ImVec2(0.0f, 20.0f));
			std::string ID = "##";
			ImGui::Text("Degree in every parts of robot:");
			ImGui::Dummy(ImVec2(0.0f, 20.0f));

			if (ImGui::CollapsingHeader("Body"))
			{
				ImGui::Text("Min:%.1f Max:%.1f [Degree]", RotateRange[0], RotateRange[1]);
				ImGui::Dummy(ImVec2(0.0f, 20.0f));

				for (int i = 7; i < 9; i++)
				{
					ImGui::Text((robot->partsNames[i]).c_str());
					ImGui::SliderAngle((ID + robot->partsNames[i]).c_str(), &(robot->rotateDegree[i]), RotateRange[0], RotateRange[1], "%.2f");
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
				}
			}

			if (ImGui::CollapsingHeader("Upper Body"))
			{
				ImGui::Text("Min:%.1f Max:%.1f [Degree]", RotateRange[0], RotateRange[1]);
				ImGui::Dummy(ImVec2(0.0f, 20.0f));

				for (int i = 0; i < 3; i++)
				{
					ImGui::Text((robot->partsNames[i]).c_str());
					ImGui::SliderAngle((ID + robot->partsNames[i]).c_str(), &(robot->rotateDegree[i]), RotateRange[0], RotateRange[1], "%.2f");
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
				}
				for (int i = 13; i < 16; i++)
				{
					ImGui::Text((robot->partsNames[i]).c_str());
					ImGui::SliderAngle((ID + robot->partsNames[i]).c_str(), &(robot->rotateDegree[i]), RotateRange[0], RotateRange[1], "%.2f");
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
				}
			}

			if (ImGui::CollapsingHeader("Lower Body"))
			{
				ImGui::Text("Min:%.1f Max:%.1f [Degree]", RotateRange[0], RotateRange[1]);
				ImGui::Dummy(ImVec2(0.0f, 20.0f));

				for (int i = 3; i < 7; i++)
				{
					ImGui::Text((robot->partsNames[i]).c_str());
					ImGui::SliderAngle((ID + robot->partsNames[i]).c_str(), &(robot->rotateDegree[i]), RotateRange[0], RotateRange[1], "%.2f");
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
				}
				for (int i = 9; i < 13; i++)
				{
					ImGui::Text((robot->partsNames[i]).c_str());
					ImGui::SliderAngle((ID + robot->partsNames[i]).c_str(), &(robot->rotateDegree[i]), RotateRange[0], RotateRange[1], "%.2f");
					ImGui::Dummy(ImVec2(0.0f, 20.0f));
				}
			}
		}
		ImGui::End();
	}
}

void ImGui_window::Draw()
{
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImGui_window::loadingWindow(int num_loaded, float progress, std::vector<std::string> partsNames)
{
	if (isOpenedLoadingWindow)
	{
		if (ImGui::Begin("loading panel", &isOpenedLoadingWindow))
		{
			ImGui::SetWindowFontScale(TextSize);
			ImGui::ProgressBar(progress, ImVec2(500.0f, 0.0f));
			if (progress != 1.0)
				ImGui::Text((partsNames[num_loaded] + ".obj").c_str());
		}
		ImGui::End();
	}
}

void ImGui_window::roateDataWindow(Robot *robot)
{
	if (isOpenedRotationDataWindow)
	{
		if (ImGui::Begin("Rotation Data", &isOpenedRotationDataWindow))
		{
			ImGui::SetWindowFontScale(TextSize);
			ImGui::Dummy(ImVec2(0.0f, 20.0f));
			ImGui::Text("roate Degree of parts in robots:");
			ImGui::Dummy(ImVec2(0.0f, 20.0f));
			if (ImGui::BeginTable("table", 2, ImGuiTableFlags_Borders))
			{
				ImGui::TableSetupColumn("Name");
				ImGui::TableSetupColumn("Degree");
				ImGui::TableHeadersRow();
				ImGui::TableNextColumn();

				std::stringstream buffer;
				buffer << std::fixed << std::setprecision(2);

				for (size_t i = 0; i < robot->partsNames.size() - 1; i++)
				{
					ImGui::Text(robot->partsNames[i].c_str());
					ImGui::TableNextColumn();

					buffer << std::setw(6) << Radian2Deg(robot->rotateDegree[i]);
					ImGui::Text(buffer.str().c_str());
					ImGui::TableNextColumn();
					buffer.str("");
				}
				ImGui::EndTable();
			}
		}
		ImGui::End();
	}
}

void ImGui_window::MenuBar()
{
	if (ImGui::BeginMainMenuBar())
	{
		ImGui::SetWindowFontScale(TextSize);
		if (ImGui::BeginMenu("File"))
		{
			ImGui::MenuItem("Quit");
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Edit"))
		{
			if (ImGui::BeginMenu("layout"))
			{
				ImGui::SetWindowFontScale(TextSize);

				ImGui::MenuItem("Setting panel", "", &isOpenedSettingWindow);
				ImGui::MenuItem("loading panel", "", &isOpenedLoadingWindow);
				ImGui::MenuItem("Control panel", "", &isOpenedControlWindow);
				ImGui::MenuItem("Rotation Data", "", &isOpenedRotationDataWindow);
				ImGui::MenuItem("Hint", "", &isOpenedHintWindow);
				ImGui::EndMenu();
			}
			ImGui::EndMenu();
		}
	}
	ImGui::EndMainMenuBar();
}

void ImGui_window::Hint()
{
	if (isOpenedHintWindow)
	{

		if (ImGui::Begin("Hint", &isOpenedHintWindow))
		{
			ImGui::SetWindowFontScale(TextSize);
			ImGui::Text("Right-click -> rotate");
			ImGui::Text("Scroll mouse -> scale");
			ImGui::Text("Spacebar -> reset camera");
		}
		ImGui::End();
	}
}

float ImGui_window::Radian2Deg(float Radian)
{
	return Radian * 180 / IM_PI;
}

void ImGui_window::Close()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}
