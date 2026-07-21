#include "RenderAssetsManager.h"
#include "DrawingSetting.h"
#include <fstream>
#include <sstream>

// すべてのアセットをロード
void RenderAssetsManager::LoadAllAssets()
{
	std::ifstream file("list/AssetsList.txt");	// アセットリストのファイルパス
	std::string line;							// ファイルの1行

	while (std::getline(file, line))
	{
		std::string loadName;	// 識別用の名前

		// モデルのデータやテクスチャを読み込む
		std::stringstream ss(line);
		std::string loadModel;		// モデル
		std::string loadTexture;	// テクスチャ

		if (!std::getline(ss, loadName, ','))
		{
			continue;
		}
		if (!std::getline(ss, loadModel, ','))
		{
			continue;
		}
		if (!std::getline(ss, loadTexture, ','))
		{
			continue;
		}

		// アセットをロードする
		Assets assets;

		StaticMesh staticmesh;
		std::u8string u8_loadModel(loadModel.begin(), loadModel.end());
		staticmesh = drawingSetting::SetStaticMesh(u8_loadModel, loadTexture);

		assets.meshRenderer.Init(staticmesh);
		assets.shader.Create("shader/litTextureVS.hlsl", "shader/litTexturePS.hlsl");
		assets.subsets = staticmesh.GetSubsets();
		assets.textures = staticmesh.GetTextures();
		drawingSetting::SetMaterial(assets.materials, staticmesh);

		m_AssetsMap[loadName] = assets;
	}
}

// アセット取得
const Assets& RenderAssetsManager::GetAssets(const std::string& name) const
{
	if (m_AssetsMap.find(name) == m_AssetsMap.end())
	{
		const std::string errorMessage = "Assets not found " + name;
		// AssetsListに書かれていないアセットが取得されたならエラー
		MessageBoxA(NULL, errorMessage.c_str(), "Error", MB_OK);
	}
	return m_AssetsMap.find(name)->second;
}