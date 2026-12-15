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



class Component
{
  protected:
      Signature ComponentSignature;
public:
};


class System
{
    Signature SystemSignature;
    std::vector<Entity> entites;

public:

    System() = default;
    ~System() = default;

    System(const Signature& signature) : SystemSignature(signature) { };

    void AddEntity(Entity entity);

    void PopEntity(Entity entity);

    std::vector<Entity>& GetSystemEntities();

   const Signature& GetSystemSignature() const;

};