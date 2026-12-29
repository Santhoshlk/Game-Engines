#include "ECS/ECS.h"
#include <algorithm>
#include "Logger.h"

int Entity::GetId() const
{
    if (id < 0)
        printf("The Entity is invalid please delete it.");
  
    return id;
}

int BaseComponent::nextid = 0;

void System::AddEntity(Entity entity)
{
    entities.push_back(entity);
}

void System::PopEntity(Entity entity)
{
    auto id = std::remove_if(entities.begin(),entities.end(),[&entity](const Entity & a)
    {
            return entity.GetId() == a.GetId();
    });

    entities.erase(id,entities.end());
}

std::vector<Entity>& System::GetSystemEntities() 
{
    return entities;
}

const Signature& System::GetSystemSignature() const
{
    return SystemSignature;
}
std::ostream& operator<< (std::ostream& ost, const Entity& entity)
{
    ost << "The Entity id is :" << entity.id << std::endl;
    return ost;
}

Entity World::CreateEntity()
{
    int id = Entities_num++;

    if (id >= entitySignature.size())
    {
        entitySignature.resize(id + 1);
    }
    
    Entity entity(id);
    Logger::Log(LogType::Info,"Entity with id :"+std::to_string(id)+"is Created.");
    EntitiesTobeAdded.insert(entity);
    return entity;
}

void World::DestroyEntity(Entity entity)
{
}

void World::Update()
{
    //Here the upadate and the system happens 

    // then the entity creation and deltetion happens.
}

void World::Render()
{
}

World::~World()
{
    for (int i = 0; i < componentPools.size(); i++)
    {
        delete  componentPools[i];
    }

    std::cout << "The world instance is destroyed." << std::endl;
}
