#ifndef ERRORHANDLING_H
#define ERRORHANDLING_H

#include "GL/glut.h"
#include <iostream>

#define ERROR (error) {std::cout << __FILE__<<" on line " << __LINE__ << " : " << error;}

//Returns a GL error if one exists after the custom message
unsigned int glErrorMessage (char CustomMessage [], char location []);
unsigned int glErrorMessage (std::string CustomMessage, std::string location);
unsigned int glErrorMessage ();
//
#endif // ERRORHANDLING_H
