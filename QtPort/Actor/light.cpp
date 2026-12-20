#include "light.h"

Light::Light ()
{
colour   = glm::vec3 (1,1,1);
position = glm::vec3 (0,0,0);

intensity = 1;
}

Light::Light (glm::vec3 pos)
{
colour   = glm::vec3 (1,1,1);
position = pos;

intensity = 1;
}
