#version 330 core



layout (location = 0) in vec3 vertexPosition_modelspace;
layout (location = 1) in vec2 VertexUV;//Just forward to fragment shader
layout (location = 2) in vec4 vertexNormalModelspace;

out vec2 UVCoord;
out vec3 positionWorldspace;
out vec3 normalCameraspace;
out vec3 eyeDirectionCameraspace;
out vec3 lightDirectionCameraspace;

uniform mat4 MVP;
uniform mat4 V;
uniform mat4 M;
uniform vec3 lightPositionWorldspace;


void main ()
{
gl_Position = MVP * (vec4(vertexPosition_modelspace,1));
positionWorldspace = (M * vec4(vertexPosition_modelspace,1)).xyz;

// Vector that goes from the vertex to the camera, in camera space.
// In camera space, the camera is at the origin (0,0,0).
vec3 vertexPositionCameraspace = (V*M*vec4(vertexPosition_modelspace,1)).xyz;
eyeDirectionCameraspace = vec3 (0,0,0) - vertexPositionCameraspace;

// Vector that goes from the vertex to the light, in camera space. M is omitted because it's identity.
vec3 lightPositionCameraspace = ( V * vec4(lightPositionWorldspace,1)).xyz;
lightDirectionCameraspace = lightPositionCameraspace + eyeDirectionCameraspace;

normalCameraspace = (V*M*vec4(vertexPosition_modelspace,0)).xyz;

UVCoord = VertexUV;
}