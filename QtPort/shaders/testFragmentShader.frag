#version 330 core



in vec2 UVCoord;
in vec3 worldPos;
in vec3 normalCameraspace;
in vec3 eyeDirectionCameraspace;
in vec3 lightDirectionCameraspace;
in vec3 positionWorldspace;

out vec3 colour;

uniform sampler2D myTextureSampler;
uniform mat4      MVP;
uniform vec3      lightPositionWorldspace;
uniform vec3      lightColour;
uniform float     lightIntensity;
uniform vec3      ambientColour;
uniform vec3      speculiarColour;

void main ()
{
vec3 materialDiffuseColour = texture2D(myTextureSampler, UVCoord).rgb;
vec3 materialAmbientColour   = ambientColour  * materialDiffuseColour;

float distance = length (lightPositionWorldspace - positionWorldspace);

//Normal of computed fragment in cameraspace
vec3 n = normalize (normalCameraspace);

//Direction to light from fragment
vec3 l = normalize (lightDirectionCameraspace);

// Cosine of the angle between the normal and the light direction, 
// clamped above 0
float cosTheta = clamp (dot (n,l),0,1);

//Eye vector towards camera:
vec3 E = normalize (eyeDirectionCameraspace);

//Direction in which the triangle reflects the light:
vec3 R = reflect (-l, n);

// Cosine of the angle between the Eye vector and the Reflect vector,
// clamped to 0
//  - Looking into the reflection -> 1
//  - Looking elsewhere -> < 1

float cosAlpha = clamp (dot (E,R), 0,1);

colour = materialAmbientColour + materialDiffuseColour*lightColour*lightIntensity*cosTheta/(distance*distance)+speculiarColour*lightIntensity*pow(cosAlpha, 5) / (distance*distance);
}