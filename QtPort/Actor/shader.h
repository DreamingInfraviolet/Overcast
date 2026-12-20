#ifndef SHADER_H
#define SHADER_H

#pragma once

#include <GL/glew.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>


/*
Guide:
To clean up the shader program, detach all the shaders using glDetachShader. Make sure the shaders are deleted if you don't need them :)

Note: Try to detach before finished using? Should work :)
*/


class Shader
{
    GLuint id;

    Shader ();
    Shader (char path[], GLint type);

    ~Shader ();

    void clear ();
    void create (char filePath [], GLint shaderType);
    void operator = (GLuint newID);


};


class ShaderProgram
{
    private:
    bool internalShaders;

    public:
    GLuint id;

    bool created;

    GLuint fragID;
    GLuint vertID;

    ShaderProgram ();
    ShaderProgram (GLuint vertexShaderID, GLuint fragmentShaderID);
    ShaderProgram (char vertShaderPath [], char fragShaderPath []);
    ~ShaderProgram ();

    void create (GLuint vertexShaderID, GLuint fragmentShaderID);
    void create (char vertShaderPath [], char fragShaderPath []);
    void clear ();
    void operator = (GLuint newID);
};

#endif // SHADER_H
