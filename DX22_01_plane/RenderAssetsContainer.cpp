#include "nlohmann/json.hpp"
#include "RenderAssetsContainer.h"
#include "DrawingSetting.h"
#include <fstream>
#include <sstream>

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