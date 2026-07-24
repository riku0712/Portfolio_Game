#include "RenderAssetsContainer.h"
#include "DrawingSetting.h"
#include <fstream>
#include <sstream>

// すべてのアセットをロード
void RenderAssetsContainer::LoadAllAssets()
{
	// 描画用アセットをまとめたリストのファイルパス
	const std::string filePath = "list/RenderAssetsList.txt"; 
	std::ifstream file(filePath);	// ファイル
	std::string line;				// ファイルから取り出した行

	// ファイルが開けなかった場合、エラーを出す
	if (!file.is_open())
	{
		const std::string errorMessage = "List not found " + filePath;
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
		std::abort();	// 強制停止（現状はこのように処理）
	}

	// 現在、取り出している行の番号
	// 何行目でエラーが起きたかの判別用
	int line_num = 0;
	while (std::getline(file, line))
	{
		++line_num;

		// 空行であれば、スキップ
		if (line.empty())
		{
			continue;
		}

		std::string load_name;		// 識別用の名前
		std::stringstream ss(line);	// モデルのデータやテクスチャを読み込む
		std::string load_model;		// モデル
		std::string load_texture;	// テクスチャ

		// カンマで区切られた名前、モデル、テクスチャを取得
		// 正しく取得できなければ、エラーを出す
		if (!std::getline(ss, load_name, ',') || !std::getline(ss, load_model, ',') || !std::getline(ss, load_texture, ','))
		{
			const std::string errorMessage = 
				" This line num is invalid " + std::to_string(line_num) + " : " + line;
			MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
			std::abort();	// 強制停止（現状はこのように処理）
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