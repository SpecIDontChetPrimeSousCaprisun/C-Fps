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
    return glm::degrees(glm::eulerAngles(worldRotationQ));
}

glm::quat Node::getWorldRotationQ() {
    return worldRotationQ; 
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

glm::quat Node::localQuat() {
    glm::quat qYaw   = glm::angleAxis(glm::radians(rotation.y), glm::vec3(0,1,0));
    glm::quat qPitch = glm::angleAxis(glm::radians(rotation.x), glm::vec3(1,0,0));
    glm::quat qRoll  = glm::angleAxis(glm::radians(rotation.z), glm::vec3(0,0,1));
    return qYaw * qPitch * qRoll;   // roll last, usually 0
}

void Node::updateWorldCoordinates() {
    if (!parent) { 
	worldPosition = position;
	worldRotationQ = localQuat();

	return;
    }

    glm::quat pq = parent->getWorldRotationQ();
    worldPosition = parent->getWorldPosition() + pq * position;
    worldRotationQ = pq * localQuat();
}

void Node::setWorldPosition(glm::vec3 pos) {
    glm::vec3 offset = pos - parent->getWorldPosition();

    position += offset;
}

glm::vec3 Node::getForward() {
    return glm::normalize(worldRotationQ * glm::vec3(0, 0, -1));
}

glm::mat4 Node::getWorldMatrix() {
    glm::mat4 model(1.0f);
    glm::vec3 worldPos = getWorldPosition();

    model = glm::translate(model, glm::vec3(worldPos));
    model *= glm::mat4_cast(getWorldRotationQ());
    model = glm::scale(model, size);

    return model;
}
