#include "ECS/ECS.h"

int Entity::GetId() const
{
    if (id < 0)
        printf("The Entity is invalid please delete it.");
  
    return id;
}

int BaseComponent::nextid = 0;

void System::AddEntity(Entity entity)
{
}

void System::PopEntity(Entity entity)
{
}

std::vector<Entity>& System::GetSystemEntities() 
{
    return entites;
}

const Signature& System::GetSystemSignature() const
{
    return SystemSignature;
}
