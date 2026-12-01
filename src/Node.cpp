#include "Node.hpp"
#include "Window.hpp"

Node::Node() : parent(nullptr) {}

Node::Node(Node* parent) {
    setParent(parent);
}

Node::~Node() {
    unparent();
}

Node* Node::getParent() {
    return parent;
}

std::vector<Node*> Node::getChildren() {
    return children;
}

void Node::setParent(Node* newParent) {
    unparent();
    parent = newParent;
    parent->children.push_back(this);
}

void Node::unparent() {
    if (!parent) return;
    for (auto it = parent->children.begin(); it != parent->children.end(); ) {
	if (*it == this) {
	    it = parent->children.erase(it);
	    break;
	} else ++it;
    }

    parent = nullptr;
}

void Node::updateChildren() {
    updateWorldCoordinates();

    for (Node* child : children) {
	child->preUpdate();
	child->update();
    }

    for (Node* child : children) {
	child->updateChildren();
    }
}

void Node::drawChildren() {
    for (Node* child : children) {
	child->draw();
    }

    for (Node* child : children) {
	child->drawChildren();
    }
}

void Node::update() {}
void Node::draw() {}

glm::vec3 Node::getWorldPosition() {
    return worldPosition;
}

glm::vec3 Node::getWorldRotation() {
    return worldRotation;
}

void Node::preUpdate() {
    applyVelocities();
    updateWorldCoordinates();
}

void Node::applyVelocities() {
    position += linearVelocity * (float)Window::dt;
    rotation += angularVelocity * (float)Window::dt;
}

glm::mat4 Node::rotAroundPoint(float rad, glm::vec3 point, glm::vec3 axis) {
    glm::mat4 t1 = glm::translate(glm::mat4(1),-point);
    glm::mat4 r = glm::rotate(glm::mat4(1),rad,axis);
    glm::mat4 t2 = glm::translate(glm::mat4(1),point);
    return t2 * r * t1;
}

void Node::updateWorldCoordinates() {
    if (!parent) { 
	worldPosition = position;
	worldRotation = rotation;

	return;
    }

    glm::vec4 worldPos = glm::vec4(position + parent->getWorldPosition(), 1.0f);

    worldPos = rotAroundPoint(glm::radians(getParent()->getWorldRotation().x), getParent()->getWorldPosition(), glm::vec3(1.0f, 0.0f, 0.0f)) * worldPos;
    worldPos = rotAroundPoint(glm::radians(-getParent()->getWorldRotation().y), getParent()->getWorldPosition(), glm::vec3(0.0f, 1.0f, 0.0f)) * worldPos;
    worldPos = rotAroundPoint(glm::radians(getParent()->getWorldRotation().z), getParent()->getWorldPosition(), glm::vec3(0.0f, 0.0f, 1.0f)) * worldPos;

    worldPosition = glm::vec3(worldPos);
    worldRotation = rotation;
}

void Node::setWorldPosition(glm::vec3 pos) {
    glm::vec3 offset = pos - parent->getWorldPosition();

    position += offset;
}
