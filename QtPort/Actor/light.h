#ifndef LIGHT_H
#define LIGHT_H

#include <glm/vec3.hpp>

class Light

{
    public:

    float intensity;

    glm::vec3 colour;
    glm::vec3 position;

    Light ();
    Light (glm::vec3 pos);

};

#endif // LIGHT_H
