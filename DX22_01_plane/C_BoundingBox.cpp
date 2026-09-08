#include "C_BoundingBox.h"
#include "C_Transform.h"
#include "DrawingSetting.h"
#include "Material.h"
#include "Texture.h"
#include "Camera.h"
#include "SceneManager.h"

// 初期化	
void C_BoundingBox::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	// シーンのカメラを取得
	m_camera = SceneManager::GetInstance().GetCamera();
	assert(m_camera != nullptr);

	Transform transform = m_c_transform->GetTransform();

	m_bounding_box = 
		Collision::MakeOBB(transform.rotation, transform.position, transform.scale.x, transform.scale.y, transform.scale.z);

	m_box_mesh = std::make_unique<BoxMesh>();
	m_box_mesh->Init(transform.scale, DirectX::SimpleMath::Color(1, 0, 0, 0.5f));

	m_mesh_renderer.Init(*m_box_mesh);
	m_shader.Create("shader/litTextureVS.hlsl", "shader/litTexturePS.hlsl");
}

void C_BoundingBox::NonStopUpdate()
{
	const std::vector<ObjectSlot>& test = ObjectContainer::GetInstance().GetAllObjects();

	// ボックス用のSUBSETを作る(全インデックスを1つのサブセットとして扱う)
	SUBSET boxSubset;
	boxSubset.MaterialIdx = 0;
	boxSubset.IndexNum = m_box_mesh->GetIndices().size();  // インデックス総数
	boxSubset.IndexBase = 0;
	boxSubset.VertexBase = 0;

	std::vector<SUBSET> subsets = { boxSubset };

	MATERIAL boxMtrl{};
	boxMtrl.Ambient = DirectX::XMFLOAT4(1, 1, 1, 1);
	boxMtrl.Diffuse = DirectX::XMFLOAT4(1, 1, 1, 1);  // 白(頂点カラーをそのまま活かす)
	boxMtrl.Specular = DirectX::XMFLOAT4(0, 0, 0, 0);
	boxMtrl.Emission = DirectX::XMFLOAT4(0, 0, 0, 0);
	boxMtrl.Shiness = 0.0f;
	boxMtrl.TextureEnable = FALSE;                          // テクスチャ不使用

	std::shared_ptr<Material> boxMaterial = std::make_shared<Material>();
	boxMaterial->Create(boxMtrl);   // ← ここでコンスタントバッファが生成され、値がGPUに送られる

	std::vector<std::shared_ptr<Material>> materials = { boxMaterial };

	// テクスチャは使わないので空でOK(isTextureEnable()がfalseならアクセスされない)
	std::vector<std::shared_ptr<Texture>> textures = {};

	// MeshDrawDataに詰める
	drawingSetting::MeshDrawData meshDrawData;
	meshDrawData.transform = m_c_transform->GetTransform();
	meshDrawData.subsets = &subsets;
	meshDrawData.materials = &materials;
	meshDrawData.textures = &textures;

	// RenderContextを用意
	drawingSetting::RenderContext context;
	context.cam = m_camera;
	context.shader = &m_shader;
	context.meshRenderer = &m_mesh_renderer;

	// 描画実行
	drawingSetting::DrawMesh3D(&context, meshDrawData);
}