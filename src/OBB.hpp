#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Mesh.hpp"

class OBB {
public:
    OBB(Mesh* mesh);

    std::vector<glm::vec3> getNormals();
private:
    glm::vec3 min = glm::vec3(0.0f);
    glm::vec3 max = glm::vec3(0.0f);
    std::vector<glm::vec3> normals;
    std::vector<std::vector<glm::vec3>> faces;
};
