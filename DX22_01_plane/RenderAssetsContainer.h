#pragma once
#include "Shader.h"
#include "Renderer.h"
#include "MeshRenderer.h"
#include "StaticMesh.h"
#include "BoxMesh.h"
#include "Material.h"
#include "Singleton.h"

//
// 描画用アセットコンテナ
//

// 全ての描画アセットを保持する。

// 機能
// ・シングルトンの機能を持つ。
// ・オブジェクトの描画に必要なアセット（描画用アセット）を管理する。
// ・「AssetsList.json」に記述されたモデル・テクスチャを読み込み、
// 　描画用アセットとして、「m_assets_map」に保存する。
// ・「AssetsList.json」で明記した名前を用いて、
// 　読み込んだ描画用アセットを取得することができる。

// 描画用アセット
struct RenderAsset
{
    MeshRenderer mesh_renderer;
    Shader     shader;
    std::vector<std::shared_ptr<Texture>>   textures;
    std::vector<SUBSET>                     subsets;
    std::vector<std::shared_ptr<Material>>  materials;
};

class RenderAssetsContainer
{
    SINGLETON(RenderAssetsContainer)
public:
    // 全アセット読み込み
    void LoadAllAssets();

    // アセット取得
    RenderAsset& GetAssets(const std::string& name);
    const RenderAsset& GetAssets(const std::string& name) const;

private:
    RenderAssetsContainer() = default;
    ~RenderAssetsContainer() = default;

    // ロード済みの描画用アセットを保存しているマップ
    std::unordered_map<std::string, RenderAsset> m_assets_map;

    // ボックスメッシュ
	BoxMesh m_box_mesh;
};