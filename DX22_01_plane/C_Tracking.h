#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"
#include "Object.h"

//
// 追跡コンポーネント
//

// 指定のオブジェクトを追跡する機能を持たせるコンポーネント。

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

	void SetTarget(ObjectID id) { m_targetID = id; }			// 追跡対象を設定
	void Start() { m_isTracking = true; }	// 追跡開始
	void Stop() { m_isTracking = false; }	// 追跡終了

private:
	C_Transform* m_c_transform;		// トランスフォームコンポーネント
	ObjectID m_targetID = { 0,0 };	// 追跡対象ID

	bool m_isTracking = false;	// 追跡するかどうか
};