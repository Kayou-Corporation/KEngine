#pragma once

#include "CoreRuntimeModule.hpp"
#include "Memory/KSharedPtr.hpp"

BEGIN_NAMESPACE_CORERUNTIME

class Scene;

/*
 *
 * Hold the scene buffers & images
 *
 */
class SceneResourcesCache
{
public:
    SceneResourcesCache() = default;
    ~SceneResourcesCache() = default;

    void BuildSceneCache(Core::KSharedPtr<Scene> scene);

private:
};

END_NAMESPACE_CORERUNTIME