#include "Component.h"

Component::Component(GameObject& associated) : associated(associated) { 
}

Component::~Component() {
}

GameObject::GameObject(){
    this->isDead = false;
}

GameObject::~GameObject(){

}

GameObject::Update(float dt){

}

GameObject::Render(){

}

GameObject::IsDead(){
    return this->isDead;
}

GameObject::RequestDelete(){
    this->isDead = true;
}

GameObject::AddComponent(Component* cpt){

}

GameObject::RemoveComponent(Component* cpt){

}

template<typename T>
T* GetComponent(){
	long unsigned int index;
	for(index=0;index<components.size();index++){
		T* component = dynamic_cast<T*>(components[index].get());
		if(component != nullptr){
			return component;
		}
	}
	return nullptr;
}

