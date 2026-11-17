#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"
#include "Object.h"

//
// 追尾コンポーネント
//

// 指定のオブジェクトを追尾する機能を持たせるコンポーネント。

// 機能
// ・

// 前方宣言
class C_Transform;

class C_Follow : public ComponentInputter<ComponentType::FOLLOW>
{
public:
	explicit C_Follow(Object& owner) : ComponentInputter(owner) {}
	~C_Follow() override {}

	void Init() override;				// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override;			// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	// 対象を設定
	void SetTarget(ObjectID id) { m_target_id = id; }
	// 対象との距離を設定
	void SetOffset(DirectX::SimpleMath::Vector3 offset) { m_offset = offset; }
	// 追尾する速度を設定
	void SetFollowSpeed(float speed) { m_follow_speed = speed; }

	void Start() { m_is_follow = true; }	// 開始
	void Stop() { m_is_follow = false; }	// 終了

	// trueであれば、対象の回転に合わせて、m_offsetを回転
	void UseTargetRotation(bool use_target_rotation) { m_use_target_rotation = use_target_rotation; }

private:
	C_Transform* m_c_transform;		// トランスフォームコンポーネント
	ObjectID m_target_id = { 0,0 };	// 対象ID

	DirectX::SimpleMath::Vector3 m_offset{};	// 対象との距離
	float m_follow_speed = 1.0f;				// 尾行する速度
	bool m_is_follow = false;		// 追尾するかどうか

	bool m_use_target_rotation = false;
};