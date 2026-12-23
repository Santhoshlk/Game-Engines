#pragma once
#include <bitset>
#include <vector>
#include <iostream>

const unsigned int Max_Components = 32;

using Signature = std::bitset<Max_Components>;


class Entity
{
    int id;

public:
    Entity() = default;

    Entity(int id)  : id(id) {}

    int GetId() const;

    bool operator ==(const Entity& other)
    {
        return id == other.id;
    }

    bool operator !=(const Entity& other)
    {
        return id != other.id;
    }
    bool operator <(const Entity& other)
    {
        return id < other.id;
    }

    bool operator > (const Entity& other)
    {
        return id > other.id;
    }

    Entity& operator=(const Entity& other)
    {
        id = other.id;
        return *this;
    }

    friend std::ostream& operator<< (std::ostream& ost, const Entity& entity);
};



class Pool
{

};

class BaseComponent
{
  protected:
      static int nextid;
};

template<typename T>
class Component : public BaseComponent
{
public:
    static int GetId()
    {
        static int id = nextid++;
        return id;
    }


};



class System
{
    Signature SystemSignature;
    std::vector<Entity> entities;

public:

    System() = default;
   virtual ~System() = default;

    System(const Signature& signature) : SystemSignature(signature) { };

    template<typename T>
    void RequiredComponents()
    {
        SystemSignature.set(Component<T>::GetId());
    }



    void AddEntity(Entity entity);

    void PopEntity(Entity entity);

    std::vector<Entity>& GetSystemEntities();

   const Signature& GetSystemSignature() const;

};

class World
{
    std::size_t Entities_num = 0;

    std::vector<Pool*> componentPools;

public:
    World() = default;

    World(const World& world) = delete;

    Entity CreateEntity();

    void DestroyEntity();

    template<typename T>
    void AddComponent();

    template<typename T>
    void DeleteComponent();

    ~World();


};