#pragma once

#include "Shader.h"
#include "Renderer.h"
#include "MeshRenderer.h"
#include "StaticMesh.h"
#include "Material.h"

// アセットをまとめたもの
struct Assets {
    MeshRenderer meshRenderer;
    Shader     shader;
    std::vector<std::shared_ptr<Texture>>   textures;
    std::vector<SUBSET>                     subsets;
    std::vector<std::shared_ptr<Material>>  materials;
};

// RenderAssetManagerクラス
// すべてのオブジェクトのアセットを管理するクラス
class RenderAssetsManager
{
public:
    RenderAssetsManager(const RenderAssetsManager&) = delete;
    RenderAssetsManager& operator=(const RenderAssetsManager&) = delete;
    static RenderAssetsManager& GetInstance()
    {
        static RenderAssetsManager instance;
        return instance;
    }
    
    // すべてのアセットをロード
	void LoadAllAssets();
    
	// アセット取得
    const Assets& GetAssets(const std::string& name) const;

private:
	RenderAssetsManager() = default;
	~RenderAssetsManager() = default;

    // ロード済みのアセットを保存しているマップ
    std::unordered_map<std::string, Assets> m_AssetsMap;
};