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

	// カメラを取得
	m_camera = &SceneManager::GetInstance().GetCamera();
	assert(m_camera != nullptr);

	DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();
	DirectX::SimpleMath::Vector3 rotation = m_c_transform->GetRotation();
	DirectX::SimpleMath::Vector3 scale = m_c_transform->GetScale();

	// 当たり判定を作成
	m_bounding_box = Collision::MakeOBB(rotation, position, scale.x, scale.y, scale.z);

#ifdef _DEBUG
	// 当たり判定表示用ボックスメッシュを作成（デバッグ時のみ）
	m_box_mesh = std::make_unique<BoxMesh>();
	m_box_mesh->Init(scale);

	m_mesh_renderer.Init(*m_box_mesh);
	m_mesh_renderer.SetColor({ 1.0f, 0.0f, 0.0f, 0.5f });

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
#endif
}

// Update完了後に更新
void C_BoundingBox::LateUpdate()
{
	// 全オブジェクトを取得
	const std::vector<ObjectSlot>& objects = ObjectContainer::GetInstance().GetAllObjects();

	DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();
	DirectX::SimpleMath::Vector3 rotation = m_c_transform->GetRotation();
	DirectX::SimpleMath::Vector3 scale = m_c_transform->GetScale();

	// 当たり判定を更新
	m_bounding_box = Collision::MakeOBB(rotation, position, scale.x, scale.y, scale.z);

	// 衝突したかどうか
	// 衝突したオブジェクトのID群を初期化
	m_hit_objects.clear();
	for (int i = 0; i < objects.size(); ++i)
	{
		// 自分自身とは判定を行わない
		if (objects[i].object.get() == &GetOwner())
		{
			continue;
		}

		// 当たり判定コンポーネントを持たなければ判定を行わない
		C_BoundingBox* hit_c_bounding_box = objects[i].object->GetComponent<C_BoundingBox>();
		if (hit_c_bounding_box == nullptr)
		{
			continue;
		}

		// 指定のオブジェクトの当たり判定を取得し、この当たり判定を衝突しているか判定
		Collision::BoundingBoxOBB hit_bounding_box = hit_c_bounding_box->GetBoundingBox();
		if (Collision::IsHit(m_bounding_box, hit_bounding_box))
		{
			// そのオブジェクトのIDを衝突したオブジェクトのID群に保存
			m_hit_objects.emplace_back(objects[i].object->GetID());
		}
	}
}

// 時間停止を受けない更新
void C_BoundingBox::NonStopUpdate()
{
#ifdef _DEBUG
	DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();
	DirectX::SimpleMath::Vector3 rotation = m_c_transform->GetRotation();
	DirectX::SimpleMath::Vector3 scale = m_c_transform->GetScale();

	Transform transform = { position, rotation, scale };

	// 当たり判定描画（デバッグ時のみ）
	drawingSetting::RenderContext renderContext = { m_camera, &m_shader, &m_mesh_renderer };
	drawingSetting::MeshDrawData meshDrawData = { transform, &m_subsets, &m_materials, NULL };
	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
#endif
}