#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
	Camera(glm::vec3 _cameraPos, float _theta, float _phi, glm::vec3 _worldUp);

	glm::vec3 cameraPos;

	glm::vec3 cameraFront;
	glm::vec3 Right;
	glm::vec3 Up;
	glm::vec3 worldUp;

	bool isSettedScrollDir;

	glm::mat4 GetViewMatrix();
	void ProcessRotation(double deltaX, double deltaY);
	void ProcessMovement(double Dir, double MouseX, double MouseY);

	void Init();

private:
	float r;
	float theta;
	float phi;

	float SenseX = 0.01f;
	float SenseY = 0.01f;

	glm::vec3 init_cameraPos;
	float init_theta;
	float init_phi;

	glm::vec3 scrollFront;
	glm::vec3 scrollRight;
	glm::vec3 scrollUp;

	void updateCameraVectors();
	void update_sphericalCoord_cameraPos();
	void update_sphericalCoord_cameraFront();
};
