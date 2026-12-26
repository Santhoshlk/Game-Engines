#pragma once
#include <bitset>
#include <vector>
#include <iostream>
#include <cassert>
#include <unordered_map>
#include <typeindex>
#include <set>

const unsigned int Max_Components = 32;

using Signature = std::bitset<Max_Components>;


class Entity
{
    int id;

public:
    Entity() = default;

    Entity(int id)  : id(id) {}

    Entity(const Entity& entity) = default;

    int GetId() const;

    bool operator ==(const Entity& other) const
    {
        return id == other.id;
    }

    bool operator !=(const Entity& other) const
    {
        return id != other.id;
    }
    bool operator <(const  Entity & other) const
    {
        return id < other.id;
    }

    bool operator > ( Entity & other) const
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

class IPool
{
public:
    virtual ~IPool() = default;
};


template<typename T>
class Pool : public IPool
{
    std::vector<T> components;

public:
    // keep the definitions is header
    Pool() = default;
    ~Pool() = default;

    Pool(unsigned int size = 50)
    {
        components.resize(size);
    }

    bool isEmpty() const
    {
        return components.empty();
    }

    int GetSize() const
    {
        return components.size();
    }

    void Addcomponent(const T& obj)
    {
        components.emplace_back(obj);
    }

    void Resize(unsigned int size)
    {
        if (size < components.size())
            return;
        components.resize(size);
    }
    

    void SetvalueatIndex(unsigned int index, const T& obj)
    {
        components[index] = obj;
    }

    T& Get(unsigned int index)
    {
        assert("Access violation out of bounds!!" && index < components.size());
        return components[index];
    }

    T& operator [] (unsigned int index)
    {
        assert("Access violation out of bounds!!" && index < components.size());
        return components[index];
    }
    

};





class World
{
    std::size_t Entities_num = 0;

    std::vector<IPool*> componentPools;

    std::vector<Signature> entitySignature;

    std::unordered_map<std::type_index, System*> systems;


    std::set<Entity> EntitiesTobeAdded;
    std::set<Entity> EntitesTobeDestroyed;

public:
    World() = default;

    World(const World& world) = delete;
    void operator =(const World& world) = delete;

    //TODO

   // CreateEntity()
   // DestroyEntity(Entity entity);
    // AddComponent(Entity entity);
    //RemoveComponent(Entity entity);
    //HasComponent(Entity entity);
    //GetComponent(Entity entity);
    //AddSystem();
    //HasSystem();
    //GetSystem();
    //RemoveSystem();

    Entity CreateEntity();
    void DestroyEntity(Entity entity);

    template<typename T>
    void AddComponent(Entity entity)
    {
         // valid entity
        if (entity.GetId() >= entitySignature.size()) return;

        entitySignature[entity.GetId()].set(Component<T>::GetId());
    }


    void Update();
    void Render();

    
  

    ~World();


};


