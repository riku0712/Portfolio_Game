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

	// 当たり判定を作成
	m_bounding_box =
		Collision::MakeOBB(transform.rotation, transform.position, transform.scale.x, transform.scale.y, transform.scale.z);

	// 当たり判定表示用ボックスメッシュを作成
	m_box_mesh = std::make_unique<BoxMesh>();
	m_box_mesh->Init(transform.scale, DirectX::SimpleMath::Color(1.0f, 0.0f, 0.0f, 0.5f));

	m_mesh_renderer.Init(*m_box_mesh);

	// シェーダオブジェクト生成
	m_shader.Create("shader/unlitTextureVS.hlsl", "shader/unlitTexturePS.hlsl");

	// サブセット情報取得
	SUBSET box_subset;
	box_subset.MaterialIdx = 0;
	box_subset.IndexNum = m_box_mesh->GetIndices().size();
	box_subset.IndexBase = 0;
	box_subset.VertexBase = 0;

	m_subsets = { box_subset };

	// マテリアル設定
	MATERIAL material{};
	material.Ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	material.Diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	material.Specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	material.Emission = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
	material.Shiness = 0.0f;
	material.TextureEnable = FALSE;

	std::shared_ptr<Material> box_material = std::make_shared<Material>();
	box_material->Create(material);

	m_materials = { box_material };
}

void C_BoundingBox::NonStopUpdate()
{
	Transform transform = m_c_transform->GetTransform();

	// 全オブジェクトを取得
	const std::vector<ObjectSlot>& objects = ObjectContainer::GetInstance().GetAllObjects();

	// 当たり判定更新
	m_bounding_box = Collision::MakeOBB(
		transform.rotation, transform.position,
		transform.scale.x, transform.scale.y, transform.scale.z);

	// 衝突したかどうか
	m_hit_objects.clear();
	for (int i = 0; i < objects.size(); ++i)
	{
		// 自分自身とは判定は行わない
		if (objects[i].object.get() == &GetOwner())
		{
			continue;
		}

		Collision::BoundingBoxOBB hit_bounding_box = 
			objects[i].object->GetComponent<C_BoundingBox>()->GetBoundingBox();

		if (Collision::IsHit(m_bounding_box, hit_bounding_box))
		{
			m_hit_objects.emplace_back(objects[i].object->GetID());
		}
	}

	drawingSetting::RenderContext renderContext = { m_camera, &m_shader, &m_mesh_renderer };
	drawingSetting::MeshDrawData meshDrawData = { transform, &m_subsets, &m_materials, NULL };
	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
}