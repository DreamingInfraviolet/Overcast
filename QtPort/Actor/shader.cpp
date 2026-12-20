#include "shader.h"





//Common:
GLuint createShader (char filePath [], GLint shaderType)
{
const char* shaderTypeStr = (shaderType == GL_FRAGMENT_SHADER) ? "fragment":"vertex";
std::cout << "Making " << shaderTypeStr << " shader \"" << filePath << "\"\n";

GLuint shaderID = glCreateShader (shaderType);

//Load shader code into string
std::string shaderCode;
std::ifstream fileStream (filePath);

if (!fileStream )
{
std::cout << "Could not open " << filePath << " ._.";
}

std::string line;
while (getline (fileStream, line))
{
if (line.size() != 0) shaderCode += line + "\n";
}
fileStream.close();
//

//Compile shader
const char * sourcePointer = shaderCode.c_str();
glShaderSource (shaderID, 1, &sourcePointer, NULL);
glCompileShader (shaderID);


//Check shader:
GLint result;
int infoLogLength;
glGetShaderiv(shaderID, GL_COMPILE_STATUS, &result);

if (result == GL_FALSE)
{
glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infoLogLength);

    std::vector<char> shaderErrorMessage(infoLogLength);
    glGetShaderInfoLog(shaderID, infoLogLength, NULL, &shaderErrorMessage[0]);
    for (int i = 0; i < infoLogLength; i ++) std::cout << shaderErrorMessage[i];
    std::cout << '\n';
}

return shaderID;
}
    //

    //Shader:
    Shader::Shader () {}
    Shader::Shader (char path[], GLint type) {create (path, type);}

    Shader::~Shader () {glDeleteShader (id);}

    void Shader::clear () {glDeleteShader (id);}

    void Shader::create (char filePath [], GLint shaderType)
    {
        id = createShader (filePath, shaderType);
    }

    void Shader::operator = (GLuint newID) {id = newID;}

    //


    //ShaderProgram:

    ShaderProgram::ShaderProgram () {created = false; internalShaders = false;}

    ShaderProgram::ShaderProgram (GLuint vertexShaderID, GLuint fragmentShaderID)
    {
        create (vertexShaderID, fragmentShaderID);
        internalShaders = false;

    }

    ShaderProgram::ShaderProgram (char vertShaderPath [], char fragShaderPath [])
    {
        fragID = createShader (vertShaderPath, GL_VERTEX_SHADER);
        vertID = createShader (fragShaderPath, GL_FRAGMENT_SHADER);

        create (vertID, fragID);
        internalShaders = true;
    }

    ShaderProgram::~ShaderProgram ()
    {
        clear();
    }

    void ShaderProgram::create (char vertShaderPath [], char fragShaderPath [])
    {
        vertID = createShader (vertShaderPath, GL_VERTEX_SHADER);
        fragID = createShader (fragShaderPath, GL_FRAGMENT_SHADER);

        create (vertID, fragID);
    }

    void ShaderProgram::clear ()

    {
        glDetachShader (id, fragID);
        glDetachShader (id, vertID);

        if (internalShaders)
        {
            glDeleteShader (fragID);
            glDeleteShader (vertID);
        }
    }

    void ShaderProgram::operator = (GLuint newID) {id = newID;}

    void ShaderProgram::create (GLuint vertexShaderID, GLuint fragmentShaderID)
{
fragID = fragmentShaderID;
vertID = vertexShaderID;


GLuint programID = glCreateProgram();

std::cout << "Making shader program (ID = " << programID << ")\n";
//Link shaders to program:
glAttachShader (programID, vertexShaderID);
glAttachShader (programID, fragmentShaderID);

//Make program:
glLinkProgram (programID);

//Check the program:
GLint result;
GLint infoLogLength;
    glGetProgramiv(programID, GL_LINK_STATUS, &result);

if (result == GL_FALSE)
{
    glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &infoLogLength);
    std::vector<char> ProgramErrorMessage((infoLogLength > 1) ? infoLogLength:1);
    glGetProgramInfoLog(programID, infoLogLength, NULL, &ProgramErrorMessage[0]);
    for (int i = 0; i < infoLogLength; i ++) std::cout << ProgramErrorMessage[i];
    std::cout << '\n';

    id = 0;
}

    id = programID;
}
    //
