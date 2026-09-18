#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"
#include "Object.h"

//
// 追視コンポーネント
//

// 指定のオブジェクトを追視する機能を持たせるコンポーネント。

// 機能
// ・追跡対象となるオブジェクトを設定し、
// 　「Start」を実行することで更新時に追跡対象に向きを向けるようになる。

// 注意点
// ・追跡対象には「C_Transform」がなければならない。

// 前方宣言
class C_Transform;

class C_Tracking : public ComponentInputter<ComponentType::TRACKING>
{
public:
	explicit C_Tracking(Object& owner) : ComponentInputter(owner) {}
	~C_Tracking() override {}

	void Init() override;				// 初期化
	void Update() override;				// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	// 対象を設定
	void SetTarget(ObjectID id) { m_target_id = id; }
	// 対象からどれだけ注視点をずらすかを設定
	void SetOffset(DirectX::SimpleMath::Vector3 offset) { m_offset = offset; }

	void Start() { m_is_tracking = true; }	// 開始
	void Stop() { m_is_tracking = false; }	// 終了

private:
	C_Transform* m_c_transform;		// トランスフォームコンポーネント
	ObjectID m_target_id = { 0,0 };	// 対象ID

	DirectX::SimpleMath::Vector3 m_offset{};	// 対象からどれだけ注視点をずらすか
	bool m_is_tracking = false;	// 追視するかどうか
};