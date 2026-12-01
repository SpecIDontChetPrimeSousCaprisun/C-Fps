#include "Window.hpp"
#include "Model.hpp"
#include "Mesh.hpp"

int main() {
    if (Window::init() != 0) return 1;
    Mesh::init();

    Model* gun = new Model("models/Gun.obj");
    gun->setParent(Window::camera);
    gun->position.z = -5.0f;
    gun->position.x = 2.0f;
    gun->position.y = -1.0f;
    //gun->rotation.y = 90.0f;

    Model* ground = new Model("models/Ground.obj");
    ground->position.y = -10.0f;
    ground->setParent(Window::parent);

    Window::mainLoop();

    return 0;
}
