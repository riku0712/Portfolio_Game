#include <iostream>
#include <fstream>
#include <sstream>
#include "nlohmann/json.hpp"
#include "RenderAssetsContainer.h"
#include "DrawingSetting.h"

#include "StaticMesh.h"
#include "BoxMesh.h"
#include "CardMesh.h"

// すべてのアセットをロード
void RenderAssetsContainer::LoadAllAssets()
{
	// 描画用アセットをまとめたリストのファイルパス
	const std::string filePath = "list/AssetsList.json"; 
	std::ifstream file(filePath);	// ファイル

	// ファイルが開けなかった場合、エラーを出す
	if (!file.is_open())
	{
		const std::string errorMessage = "List not found " + filePath;
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
		std::abort();	// 強制停止（現状はこのように処理）
	}

	nlohmann::json json_data;
	try
	{
		json_data = nlohmann::json::parse(file);
	}
	catch (const nlohmann::json::parse_error& error)
	{
		const std::string errorMessage = "JSON parse error: " + std::string(error.what());
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
		std::abort();	// 強制停止（現状はこのように処理）
	}

	// 現在、取り出している行の番号
	// 何行目でエラーが起きたかの判別用
	for (const auto & entry : json_data)
	{
		std::string load_name = entry.value("name", "");
		std::string load_model = entry.value("model", "");
		std::string load_texture = entry.value("texture_dir", "");

		if (load_name.empty() || load_model.empty())
		{
			// フィールド不足エラー
			continue;
		}

		// 描画用アセットを読み込む
		RenderAsset asset;

		// ここから下の処理は変えるかも
		StaticMesh staticmesh;
		std::u8string u8_loadModel(load_model.begin(), load_model.end());
		staticmesh = drawingSetting::SetStaticMesh(u8_loadModel, load_texture);

		asset.mesh_renderer.Init(staticmesh);
		asset.shader.Create("shader/litTextureVS.hlsl", "shader/litTexturePS.hlsl");
		asset.subsets = staticmesh.GetSubsets();
		asset.textures = staticmesh.GetTextures();
		drawingSetting::SetMaterial(asset.materials, staticmesh);

		m_assets_map[load_name] = std::move(asset);
	}

	LoadPrimitive();
}

void RenderAssetsContainer::LoadPrimitive()
{
	RenderAsset asset;

	std::unique_ptr<CardMesh> card_mesh = std::make_unique<CardMesh>();
	DirectX::SimpleMath::Vector2 scale = { 1.0f, 1.0f };
	card_mesh->Init(scale, DirectX::SimpleMath::Color(1.0f, 1.0f, 1.0f, 1.0f));

	asset.mesh_renderer.Init(*card_mesh);

	// シェーダオブジェクト生成
	asset.shader.Create("shader/unlitTextureVS.hlsl", "shader/unlitTexturePS.hlsl");

	// サブセット情報取得
	SUBSET card_subset;
	card_subset.MaterialIdx = 0;
	card_subset.IndexNum = card_mesh->GetIndices().size();
	card_subset.IndexBase = 0;
	card_subset.VertexBase = 0;

	asset.subsets = { card_subset };

	// テクスチャ読み込み
	std::shared_ptr<Texture> floor_texture = std::make_shared<Texture>();
	floor_texture->Load("assets/texture/Designer.png");
	asset.textures = { floor_texture };

	// マテリアル設定
	MATERIAL material{};
	material.Ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	material.Diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	material.Specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	material.Emission = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	material.Shiness = 0.0f;
	material.TextureEnable = TRUE;

	std::shared_ptr<Material> card_material = std::make_shared<Material>();
	card_material->Create(material);
	asset.materials = { card_material };

	m_assets_map["StageFloor"] = std::move(asset);
}

// アセット取得
RenderAsset& RenderAssetsContainer::GetAssets(const std::string& name)
{
	auto asset = m_assets_map.find(name);
	if (asset == m_assets_map.end())
	{
		// m_asset_mapに存在しない描画用アセットが取得されたなら、エラーを出す
		const std::string errorMessage = "Assets not found " + name;
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
		std::abort();	// 強制停止（現状はこのように処理）
	}
	return asset->second;
}
const RenderAsset& RenderAssetsContainer::GetAssets(const std::string& name) const
{
	auto asset = m_assets_map.find(name);
	if (asset == m_assets_map.end())
	{
		// m_asset_mapに存在しない描画用アセットが取得されたなら、エラーを出す
		const std::string errorMessage = "Assets not found " + name;
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
		std::abort();	// 強制停止（現状はこのように処理）
	}
	return asset->second;
}