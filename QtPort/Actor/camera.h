#ifndef CAMERA_H
#define CAMERA_H

#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/transform.hpp"
//#include "mainGameVariables.h"


class Camera
{
float pitch;
void rotateUpDownInternal(float angle);

public:

glm::mat4 matrix;

glm::vec4 position;
glm::vec4 rotation;

glm::vec4 target;

glm::vec3 up;


Camera (float x, float y, float z);
Camera ();

void moveAbsolute (float x, float y, float z);

void moveForwards (float distance);
void moveBackwards (float distance);
void moveLeft (float distance);
void moveRight (float distance);


void setPosition(float x, float y, float z);

void rotateRight (float angle);
void rotateLeft  (float angle);
void rotateUp (float angle);
void rotateDown  (float angle);

void generateMatrix ();

};

#endif // CAMERA_H
