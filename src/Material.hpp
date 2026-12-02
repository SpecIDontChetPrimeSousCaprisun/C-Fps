#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Texture.hpp"

class Material {
public:
    Texture diffuse;
    Texture specular;
    glm::vec3 color = glm::vec3(0.5f, 0.5f, 0.5f);
    bool useColor = false;
    float shininess = 32.0f;
};
