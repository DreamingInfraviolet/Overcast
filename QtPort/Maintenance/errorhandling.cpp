#include "Maintenance/errorhandling.h"



//Returns a GL error if one exists after the custom message
unsigned int glErrorMessage (char CustomMessage [], char location[])
{
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
    {
    std::cout << "(" << location << "  " <<CustomMessage << "Error " << error << " (" << error << ")\n";
    }

    return error;
}
unsigned int glErrorMessage (const char CustomMessage [], const char location[])
{
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
    {
    std::cout << "(" << location << "  " << CustomMessage << "Error " << error << " (" << error << ")\n";
    }
    return error;
}
unsigned int glErrorMessage ()
{
    GLenum error = glGetError();
    if (error != GL_NO_ERROR)
    {
    std::cout << "Error " << error << " (" << error << ")\n";
    }
    return error;
}
//
