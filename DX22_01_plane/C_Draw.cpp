//#include "C_Draw.h"
//#include "C_Transform.h"
//#include "ObjectContainer.h"
//#include "RenderAssetsContainer.h"
//#include "DrawingSetting.h"
//#include "Shader.h"
//#include "MeshRenderer.h"
//#include "Material.h"
//#include "Texture.h"
//#include "Camera.h"
//
//// 初期化
//void C_Draw::Init()
//{
//	//m_transform = GetOwner().GetComponent<C_Transform>();
//
//	RenderAsset assets;
//
//	ObjectType type = GetOwner().GetType();
//	switch (type)
//	{
//	case ObjectType::PLAYER:
//		assets = RenderAssetsContainer::GetInstance().GetAssets("Player");
//		break;
//	case ObjectType::ENEMY:
//		assets = RenderAssetsContainer::GetInstance().GetAssets("Zombie");
//		break;
//	}
//	m_mesh_renderer = std::make_unique<MeshRenderer>(assets.mesh_renderer);
//
//	// シェーダオブジェクト生成
//	m_shader = std::make_unique<Shader>(assets.shader);
//
//	// サブセット情報取得
//	m_subsets = assets.subsets;
//
//	// テクスチャ情報取得
//	m_textures = assets.textures;
//
//	// マテリアル設定
//	m_materials = assets.materials;
//}
//
//// 時間停止を受けない更新
//void C_Draw::NonStopUpdate()
//{
//	//drawingSetting::RenderContext renderContext = { m_camera.get(), m_shader.get(), m_mesh_renderer.get()};
//	//drawingSetting::MeshDrawData meshDrawData = { , &m_subsets, &m_materials, &m_textures};
//	//drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
//}
//
//// 終了
//void C_Draw::Uninit()
//{
//
//}