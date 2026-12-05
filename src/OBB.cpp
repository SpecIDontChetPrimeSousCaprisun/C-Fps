#include "OBB.hpp"

OBB::OBB(Mesh* mesh) {
    std::vector<Vertex> vertices = mesh->getVertices();

    for (Vertex vert : vertices) {
	if (vert.position.x < min.x) min.x = vert.position.x;
	else if (vert.position.x > max.x) max.x = vert.position.x;

	if (vert.position.y < min.y) min.y = vert.position.y;
	else if (vert.position.y > max.y) max.y = vert.position.y;

	if (vert.position.z < min.z) min.z = vert.position.z;
	else if (vert.position.z > max.z) max.z = vert.position.z;
    }

    std::vector<glm::vec3> face;

    face.push_back(min);
    face.push_back(glm::vec3(min.x, min.y, max.z));
    face.push_back(glm::vec3(max.x, min.y, min.z));
    face.push_back(glm::vec3(max.x, min.y, max.z));

    faces.push_back(face);

    face.clear();

    face.push_back(min);
    face.push_back(glm::vec3(min.x, min.y, max.z));
    face.push_back(glm::vec3(min.x, max.y, min.z));
    face.push_back(glm::vec3(min.x, max.y, max.z));

    faces.push_back(face);

    face.clear();

    face.push_back(min);
    face.push_back(glm::vec3(min.x, max.y, min.z));
    face.push_back(glm::vec3(max.x, min.y, min.z));
    face.push_back(glm::vec3(max.x, max.y, min.z));

    faces.push_back(face);

    face.clear();

    face.push_back(max);
    face.push_back(glm::vec3(min.x, max.y, max.z));
    face.push_back(glm::vec3(max.x, min.y, max.z));
    face.push_back(glm::vec3(min.x, min.y, max.z));

    faces.push_back(face);

    face.clear();

    face.push_back(max);
    face.push_back(glm::vec3(min.x, max.y, max.z));
    face.push_back(glm::vec3(max.x, max.y, min.z));
    face.push_back(glm::vec3(min.x, max.y, min.z));

    faces.push_back(face);

    face.clear();

    face.push_back(max);
    face.push_back(glm::vec3(max.x, min.y, max.z));
    face.push_back(glm::vec3(max.x, max.y, min.z));
    face.push_back(glm::vec3(max.x, min.y, min.z));

    faces.push_back(face);

    int i = 0;
    glm::mat4 model = mesh->getWorldMatrix();

    for (std::vector<glm::vec3> face : faces) {
	int ii = 0;

	for (glm::vec3 vert : face) {
	    faces[i][ii] = glm::vec3(model * glm::vec4(vert, 1.0f));
    
	    ii++;
	}

	i++;
    }
}
