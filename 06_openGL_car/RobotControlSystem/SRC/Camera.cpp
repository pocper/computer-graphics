#include "Camera.h"

// #include <iostream>
//#include "glm/gtx/string_cast.hpp"

/* 
	In openGL
				Y
				^
				|
				|
				|
				/_________________X
			/		
		/
	Z

	r = the distance from camera position to origin
	theta = the angle between camera position and z-axis
	phi = the angle between camera position and y-axis

*/

Camera::Camera(glm::vec3 _cameraPos, float _theta, float _phi, glm::vec3 _worldUp)
	: init_cameraPos(_cameraPos),
	  cameraPos(_cameraPos),
	  init_theta(_theta),
	  theta(_theta),
	  init_phi(_phi),
	  phi(_phi),
	  worldUp(_worldUp)
{
	Init();
}

void Camera::Init()
{
	cameraPos = init_cameraPos;
	r = 1;
	theta = init_theta;
	phi = init_phi;

	update_sphericalCoord_cameraFront();

	updateCameraVectors();

	scrollFront = glm::vec3(0);
	scrollRight = glm::vec3(0);
	scrollUp = glm::vec3(0);

	isSettedScrollDir = false;
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(cameraPos, cameraPos + cameraFront, worldUp);
}

void Camera::ProcessRotation(double deltaX, double deltaY)
{
	theta -= static_cast<float>(deltaX) * SenseX;
	phi += static_cast<float>(deltaY) * SenseY;
	update_sphericalCoord_cameraPos();
	update_sphericalCoord_cameraFront();
	updateCameraVectors();
}

void Camera::ProcessMovement(double Dir, double deltaX, double deltaY)
{
	if (!isSettedScrollDir)
	{
		scrollFront = cameraFront;
		scrollRight = Right;
		scrollUp = Up;

		isSettedScrollDir = true;
	}

	cameraPos += glm::normalize(scrollFront + static_cast<float>(deltaX) * scrollRight + static_cast<float>(deltaY) * scrollUp) * static_cast<float>(Dir) * 0.1f;

	r = glm::length(cameraPos);
	theta = glm::atan(cameraPos.x, cameraPos.z);
	phi = glm::acos(cameraPos.y / r);

	updateCameraVectors();
}

void Camera::update_sphericalCoord_cameraPos()
{
	cameraPos.x = r * glm::sin(phi) * glm::sin(theta);
	cameraPos.y = r * glm::cos(phi);
	cameraPos.z = r * glm::sin(phi) * glm::cos(theta);
}

void Camera::update_sphericalCoord_cameraFront()
{
	cameraFront.x = glm::sin(phi) * glm::sin(theta);
	cameraFront.y = glm::cos(phi);
	cameraFront.z = glm::sin(phi) * glm::cos(theta);
	//from sphere coordinate point to origin
	cameraFront = -cameraFront;
}

void Camera::updateCameraVectors()
{
	Right = glm::normalize(glm::cross(cameraFront, worldUp));
	Up = glm::normalize(glm::cross(Right, cameraFront));
}
