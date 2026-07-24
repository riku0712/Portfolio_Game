#pragma once
#include <string>
#include <vector>
#include "Material.h"
#include "C_Transform.h"
class StaticMesh;
class Camera;
class Shader;
class MeshRenderer;
class Texture;


// 描画設定関係
namespace drawingSetting
{
	// 描画時に必要な共通コンテキストをまとめた構造体
	struct RenderContext
	{
		Camera* cam;
		Shader* shader;
		MeshRenderer* meshRenderer;
	};

	// 1つのメッシュ（またはインスタンス）を描画するためのデータ群
	struct MeshDrawData
	{
		Transform transform;
		std::vector<SUBSET>* subsets;
		std::vector<std::shared_ptr<Material>>* materials;
		std::vector<std::shared_ptr<Texture>>* textures;
	};

	// スタティックメッシュ設定
	StaticMesh SetStaticMesh(std::u8string modelName, std::string textureName);

	// マテリアル設定
	void SetMaterial(std::vector<std::shared_ptr<Material>>& materials, StaticMesh& staticmesh);

	// 3D描画
	void DrawMesh3D(RenderContext* renderContext, MeshDrawData meshDrawData);
}