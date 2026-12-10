#include "Scene/Scene.hpp"

BEGIN_NAMESPACE_CORERUNTIME

void Scene::Begin()
{
    m_contextID = m_entityIdAllocator.Allocate();
}

void Scene::Update()
{

}

void Scene::Close()
{
    m_entityIdAllocator.Free(m_contextID);
}

void Scene::Temporary_AddObject(const Temporary_Object& object)
{
    EntityID entityId = m_entityIdAllocator.Allocate();
    m_entities[entityId] = object;
}

END_NAMESPACE_CORERUNTIME
