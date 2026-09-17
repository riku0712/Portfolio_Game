#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"
#include "Object.h"

//
// 尾行コンポーネント
//

// 指定のオブジェクトを尾行する機能を持たせるコンポーネント。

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
	void SetTarget(ObjectID id) { m_targetID = id; }
	// 対象との距離を設定
	void SetDistance(DirectX::SimpleMath::Vector3 distance) { m_distance = distance; }
	// 尾行する速度を設定
	void SetFollowSpeed(float speed) { m_followSpeed = speed; }

	void Start() { m_isFollow = true; }	// 開始
	void Stop() { m_isFollow = false; }	// 終了

private:
	C_Transform* m_c_transform;		// トランスフォームコンポーネント
	ObjectID m_targetID = { 0,0 };	// 対象ID

	DirectX::SimpleMath::Vector3 m_distance{};	// 対象との距離
	float m_followSpeed = 1.0f;					// 尾行する速度

	bool m_isFollow = false;	// 尾行するかどうか
};