#pragma once

#include "Renderer3D.hpp"
#include "ShadersDataTable.hpp"
BEGIN_NAMESPACE_3DRENDERER

class ForwardRenderer3D : public Renderer3D
{
public:
    ForwardRenderer3D() = delete;
    ForwardRenderer3D(uint32_t frameInFlight);
    ~ForwardRenderer3D() override;

    void SetupRenderer() override;
    void CleanupRenderer() override;
    void Draw(const SceneRenderTargets& renderTargets) override;

private:
    void CreateShaderTable() override;
    void DestroyShaderTable() override;
    void ResolveRessources() override;

    void CreateBasePass();
    void DestroyBasePass();
};

END_NAMESPACE_3DRENDERER