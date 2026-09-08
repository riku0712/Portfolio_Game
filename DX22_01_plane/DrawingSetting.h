#pragma once
#include <string>
#include <vector>
#include <SimpleMath.h>
#include "Material.h"
#include "C_Transform.h"
#include "Shader.h"

class StaticMesh;
class BoxMesh;
class Camera;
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

	// スタティックメッシュを設定
	StaticMesh SetStaticMesh(std::u8string modelName, std::string textureName);

	// ボックスメッシュを設定
	BoxMesh SetBoxMesh(Transform transform, DirectX::SimpleMath::Color color);

	// マテリアルを設定
	void SetMaterial(std::vector<std::shared_ptr<Material>>& materials, StaticMesh& staticmesh);

	// 描画（3D）
	void DrawMesh3D(RenderContext* renderContext, MeshDrawData meshDrawData);
}