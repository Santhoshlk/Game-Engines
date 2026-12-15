#pragma once
#include <bitset>
#include <vector>

const unsigned int Max_Components = 32;

using Signature = std::bitset<Max_Components>;

class Entity
{
    int id;

public:
    Entity() = default;

    Entity(int id)  : id(id) {}

    int GetId() const;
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
    std::vector<Entity> entites;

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

class Registy
{
    
};