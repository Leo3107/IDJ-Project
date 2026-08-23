#include "Component.h"

Component::Component(GameObject& associated) : associated(associated) {
}

Component::~Component() {
}

void Component::Start() {
}

virtual void NotifyCollision(GamaObject& other);