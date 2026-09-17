#pragma once
#include <cstdint>
#include "ComponentBase.h"

//
// プレイヤー動作コンポーネント
//

// プレイヤーの動作を持たせるコンポーネント。

// 機能
// ・

// 前方宣言
class C_Transform;

class C_PlayerMovement : public ComponentInputter<ComponentType::PLAYER_MOVEMENT>
{
public:
	explicit C_PlayerMovement(Object& owner) : ComponentInputter(owner) {}
	~C_PlayerMovement() override {};

	void Init() override;				// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override;			// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

private:
	C_Transform* m_c_transform;	// トランスフォームコンポーネント
};