#pragma once
#include "ComponentBase.h"
#include "Collision_suzuki.h"
#include "ObjectContainer.h"
#include "BoxMesh.h"
#include "MeshRenderer.h"
#include "Shader.h"

//
// BOX状の当たり判定コンポーネント
//

// オブジェクトの当たり判定を制御するコンポーネント。

// 機能
// ・OBBによる当たり判定の管理をする。
// ・Transformに応じた当たり判定の更新し、シーン上の全てのオブジェクトと衝突判定を行う。
// ・衝突したオブジェクトはHitObjects()で取得可能。
// ・デバッグ時のみ当たり判定を表示する。

// 前方宣言
class C_Transform;
class Material;
class Camera;

class C_BoundingBox : public ComponentInputter<ComponentType::BOUNDING_BOX>
{
public:
	explicit C_BoundingBox(Object& owner) : ComponentInputter(owner) {}
	~C_BoundingBox() override {};

	void Init() override;			// 初期化
	void Update() override {};		// 更新
	void LateUpdate() override;		// Update完了後に更新
	void NonStopUpdate() override;	// 時間停止を受けない更新
	void Uninit() override {};		// 終了

	// 当たり判定を取得
	const Collision::BoundingBoxOBB& GetBoundingBox() const { return m_bounding_box; }

	// 衝突したオブジェクトを取得 
	const std::vector<ObjectID>& HitObjects() const { return m_hit_objects; }

private:
	Collision::BoundingBoxOBB m_bounding_box;	// 当たり判定
	std::vector<ObjectID> m_hit_objects;		// 衝突したオブジェクト

	C_Transform* m_c_transform = nullptr;	// トランスフォームコンポーネント

	std::unique_ptr<BoxMesh> m_box_mesh;	// 当たり判定表示用ボックスメッシュ

	Shader m_shader;				// シェーダー
	MeshRenderer m_mesh_renderer;	// 頂点バッファ・インデックスバッファ・インデックス数

	std::vector<std::shared_ptr<Material>> m_materials;	// マテリアル
	std::vector<SUBSET> m_subsets;						// サブセット

	Camera* m_camera = nullptr;	// カメラ
};