#include "C_Draw.h"
#include "ObjectContainer.h"
#include "RenderAssetsContainer.h"
#include "DrawingSetting.h"
#include "Material.h"
#include "Texture.h"
#include "camera.h"
#include "SceneManager.h"
#include "C_Transform.h"

// 初期化
void C_Draw::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	// カメラを取得
	m_camera = &SceneManager::GetInstance().GetCamera();
	assert(m_camera != nullptr);

	RenderAsset assets;

	ObjectType type = GetOwner().GetType();
	switch (type)
	{
	case ObjectType::PLAYER:
		assets = RenderAssetsContainer::GetInstance().GetAssets("Player");
		break;
	case ObjectType::ENEMY:
		assets = RenderAssetsContainer::GetInstance().GetAssets("Zombie");
		break;
	case ObjectType::STAGE_FLOOR:
		assets = RenderAssetsContainer::GetInstance().GetAssets("StageFloor");
		break;
	default:
		assets = RenderAssetsContainer::GetInstance().GetAssets("Player");
		break;
	}
	m_mesh_renderer = assets.mesh_renderer;

	// シェーダオブジェクト生成
	m_shader = assets.shader;

	// サブセット情報取得
	m_subsets = assets.subsets;

	// テクスチャ情報取得
	m_textures = assets.textures;

	// マテリアル設定
	m_materials = assets.materials;
}

// 時間停止を受けない更新
void C_Draw::NonStopUpdate()
{
	drawingSetting::RenderContext renderContext = { m_camera, &m_shader, &m_mesh_renderer};
	drawingSetting::MeshDrawData meshDrawData = { m_c_transform->GetTransform(), &m_subsets, &m_materials, &m_textures};
	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
}

void C_Draw::SetUVOffset(float u, float v) 
{
	m_mesh_renderer.SetUVOffset(u, v);
}

void C_Draw::SetUV(int32_t index, float u, float v)
{
	m_mesh_renderer.SetUV(index, u, v);
}

void C_Draw::SetUVScale(float scale_u, float scale_v)
{
	m_mesh_renderer.SetUVScale(scale_u, scale_v);
}