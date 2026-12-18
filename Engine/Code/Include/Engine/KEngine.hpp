#pragma once
#include "CoreModule.hpp"

#include "AssetManager/AssetRegistry.hpp"
#include "AssetManager/SoftAssetReference.hpp"

#include "Window/Window.hpp"
#include "Window/WindowRenderer.hpp"
#include "RHI/API/Surface.hpp"

#include "ThreadPool.hpp"
#include "Memory/KUniquePtr.hpp"

#include "RHI/API/Instance.hpp"
#include "RHI/API/Device.hpp"
#include "RHI/API/RHI.hpp"
#include "Renderer3D/Renderer3D.hpp"

BEGIN_NAMESPACE_CORE
#define ENGINE_QUEUE_ASSET "AssetLoaderQueue"
#define ENGINE_QUEUE_PHYSICS "PhysicsLoaderQueue"

#define KENGINE_VERSION Version(0, 0, 1)

struct KEngineSpecs
{
    WindowNamespace::WindowAPI windowAPI;
    uint32_t windowWidth;
    uint32_t windowHeight;
    std::string windowName;
    bool allowWindowResize;

    Version version;

    std::unordered_map<std::string_view, int> priorityQueuesThreadsCount;

    RendererAPI rendererAPI;
    std::vector<DebugLayers> debugLayers;
};

class KEngine
{
public:
    KAPI explicit KEngine(const KEngineSpecs& specs);
    KAPI ~KEngine();

    // TO BE USED ONLY 1 TIME
    KAPI static void Init(const KEngineSpecs& specs);
    KAPI static void Clean();
    KAPI static void Shutdown();
    KAPI static void Update();

    KAPI static KEngine& Get();

    void CreateAsset(const std::string& assetPath, const std::string& assetName, const AssetManager::AssetType type = AssetManager::AssetType::DefaultGuess)
    {
        m_assetRegistry->CreateAsset(assetPath, assetName, type);
    }

    void DestroyAsset(const std::string& name)
    {
        m_assetRegistry->DestroyAsset(name);
    }

    template<typename AssetDerived>
    AssetManager::KSoftAssetRef<AssetDerived> GetAsset(uint32_t id)
    {
        return m_assetRegistry->GetAsset<AssetDerived>(id);
    }

    template<typename AssetDerived>
    AssetManager::KSoftAssetRef<AssetDerived> GetAsset(const std::string& name)
    {
        return m_assetRegistry->GetAsset<AssetDerived>(name);
    }

    Core::KSharedPtr<WindowNamespace::Window> GetWindow() const
    {
        return m_window;
    }

    SurfaceHandle GetWindowSurface() const
    {
        return m_windowSurface;
    }

    DeviceHandle GetDevice() const
    {
        return m_deviceHandle;
    }

public:
    KAPI KEngine() = delete;
    KAPI KEngine(KEngine const&) = delete;
    KAPI KEngine& operator=(KEngine const&) = delete;
    KAPI KEngine(KEngine&&) = delete;
    KAPI KEngine& operator=(KEngine&&) = delete;

protected:
    // Window :
    Core::KSharedPtr<WindowNamespace::Window> m_window;
    SurfaceHandle m_windowSurface;

    // RHI :
    InstanceHandle m_rhiInstance;
    DeviceHandle m_deviceHandle;

    // ThreadPool
    ThreadPool m_pool;
    std::vector<std::string_view> m_queueNames;
    int m_minimumThreads = 2;

    // Assets
    KUniquePtr<AssetManager::AssetRegistry> m_assetRegistry;

    // Renderer


    // Self reference for singleton
    inline static KUniquePtr<KEngine> m_instance{nullptr};

private:
    void CleanInternal();
};

END_NAMESPACE_CORE