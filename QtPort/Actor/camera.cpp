#include "camera.h"

#include <iostream>

#include "camera.h"
#include "Maintenance/mathdrak.h"
#include "Settings/GameSettings.h"
extern GameSettings gameSett;

Camera::Camera ()
{
position = glm::vec4 (0.0f, 0.0f, 0.0f, 1.0f);
target = glm::vec4 (1.0f,0.0f,0.0f, 0.0f);
up = glm::vec3 (0.0f, 1.0f, 0.0f);

pitch = 0;

generateMatrix ();
}


Camera::Camera (float x, float y, float z)
{
position = glm::vec4 (x,y,z,1.0f);
target = glm::vec4 (0.0f, y, z, 0.0f);
up = glm::vec3 (0.0f, 1.0f, 0.0f);

pitch = 0;

generateMatrix ();
}



void Camera::moveAbsolute (float x, float y, float z)
{
position += glm::vec4 (x,y,z,0.0f);

target [0]  += x;
target [1]  += y;
target [2]  += z;

generateMatrix ();
}


void Camera::moveForwards (float distance)
{
glm::vec4 newPositionOffset = glm::normalize (target-position)*distance;

position += newPositionOffset;
target	 += newPositionOffset;


generateMatrix ();
}

void Camera::moveBackwards (float distance)
{
moveForwards (-distance);
}

void Camera::moveLeft (float distance)
{
moveRight (-distance);
}

void Camera::moveRight (float distance)
{
float direction = atan2 (target.z-position.z, target.x-position.x)+halfPIf;

glm::vec3 newPositionOffset;

newPositionOffset.x = distance*cos(direction);
newPositionOffset.z = distance*sin(direction);

target.x += newPositionOffset.x;
target.z += newPositionOffset.z;

position.x += newPositionOffset.x;
position.z += newPositionOffset.z;

generateMatrix ();
}

void Camera::setPosition (float x, float y, float z)
{
position = glm::vec4 (x,y,z, 1.0f);

target [0] = target[0] += x;
target [1] = target[1] += y;
target [2] = target[2] += z;

generateMatrix ();
}


//Takes in radians
void Camera::rotateRight (float angle)
{
    rotateLeft (-angle);
}

void Camera::rotateLeft (float angle)
{

target -= position;
target = glm::rotate (angle, glm::vec3(0,1,0)) * target;
target += position;

generateMatrix();
}


void Camera::rotateUp (float angle)
{
pitch += angle;
float overMaxTop	  = pitch - gameSett.cameraMaxLookUp;
float overMaxBottom =  gameSett.cameraMaxLookDown - pitch;

if (overMaxTop > 0)
    {
        angle -= overMaxTop;
        pitch -= overMaxTop;
    }
else if (overMaxBottom >0)
    {
        angle += overMaxBottom;
        pitch += overMaxBottom;
    }
rotateUpDownInternal (angle);
}

void Camera::rotateDown  (float angle) //Dodgy
{
pitch -= angle;

float overMaxTop   = pitch - gameSett.cameraMaxLookUp;
float overMaxBottom =  gameSett.cameraMaxLookDown - pitch;

if (overMaxTop > 0)
    {
        angle -= overMaxTop;
        pitch -= overMaxTop;
    }
else if (overMaxBottom >0)
    {
        angle += overMaxBottom;
        pitch += overMaxBottom;
    }

    rotateUpDownInternal (-angle);
}

void Camera::rotateUpDownInternal (float angle)
{
//First, rotate to a usable axis:
float direction = toDegrees (atan2 (target.z-position.z, target.x-position.x)+halfPIf);

target -= position;
target = glm::rotate (direction, glm::vec3(0,1,0)) * target;
target = glm::rotate (angle, glm::vec3(1,0,0)) * target;
target = glm::rotate (-direction, glm::vec3(0,1,0)) * target;
target += position;

generateMatrix();
}


void Camera::generateMatrix ()
{
matrix = glm::lookAt (glm::vec3(position[0],position[1],position[2]), glm::vec3(target[0],target[1],target[2]), up);
}
