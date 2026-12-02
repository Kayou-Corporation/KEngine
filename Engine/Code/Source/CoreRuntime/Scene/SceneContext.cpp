#include "Scene/SceneContext.hpp"

#include "SoftAssetReference.hpp"
#include "Engine/KEngine.hpp"
#include <glm/gtc/matrix_transform.hpp>

BEGIN_NAMESPACE_CORERUNTIME

void SceneManager::OpenScene(const std::string& sceneName)
{
    (void)sceneName;

    m_currentScene = Core::KUniquePtr<Scene>();

    /// Temporary :
    AssetManager::KSoftAssetRef<CoreObject::StaticMesh> softVikingRoomMesh = Core::KEngine::Get().GetAsset<CoreObject::StaticMesh>("viking_room");
    AssetManager::KSoftAssetRef<CoreObject::Texture2D> softVikingRoomTexture = Core::KEngine::Get().GetAsset<CoreObject::Texture2D>("texture");

    Core::KSharedPtr<CoreObject::StaticMesh> vikingRoomMesh = softVikingRoomMesh.Get();
    Core::KSharedPtr<CoreObject::Texture2D> vikingRoomTexture = softVikingRoomTexture.Get();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
    model = glm::rotate(model, glm::radians(90.f), glm::vec3(1.0f, 0, 0.0f));
    model = glm::rotate(model, glm::radians(180.f), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(2.0f, 2.0f, 2.0f));

    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

    Temporary_StaticMeshModel tempModel;
    tempModel.model = glm::transpose(model);
    tempModel.normal = normalMatrix;

    m_currentScene->Temporary_AddStaticMesh(tempModel, vikingRoomMesh, vikingRoomTexture);
}

void SceneManager::CloseScene()
{
}

END_NAMESPACE_CORERUNTIME
