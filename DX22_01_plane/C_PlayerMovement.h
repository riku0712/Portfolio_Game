#pragma once
#include <SimpleMath.h>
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
class C_Draw;

// プレイヤーのステータスをまとめた構造体
struct PlayerStatus
{
	float now_speed;	// 現在の速度（正=前進、負=後退）
	float max_speed;	// 最高速度
	float acceleration;	// 加速力

	float rush_power;	// 突進力
	int charge_amount;	// チャージ量（最大100）
	float charge_speed;	// チャージ速度
};

class C_PlayerMovement : public ComponentInputter<ComponentType::PLAYER_MOVEMENT>
{
public:
	explicit C_PlayerMovement(Object& owner) : ComponentInputter(owner) {}
	~C_PlayerMovement() override {};

	void Init() override;				// 初期化
	void Update() override;				// 更新
	void LateUpdate() override;			// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

private:
	C_Transform* m_c_transform;	// トランスフォームコンポーネント
	C_Draw* m_c_draw;			// 描画コンポーネント

	PlayerStatus m_player_status;	// プレイヤーのステータス

	DirectX::SimpleMath::Vector3 m_init_position{};	// 初期座標
	float m_forward_limit;							// 前進できる限界座標
	float m_backward_limit;							// 後退できる限界座標
	bool m_is_set_init_position = false;	// 初期座標を設定したかどうか

	// 入力された方向に向ける
	void Turn();

	// 前進の速度を上げる
	void ForwardSpeedUp();
	// 後退の速度を上げる
	void BackSpeedUp();

	// 前後移動
	void MoveForwardAndBack(DirectX::SimpleMath::Vector3& position);
	// 左右移動
	void MoveLeftAndRight(DirectX::SimpleMath::Vector3& position) const;

	// 初期座標へ戻す
	void ReturnInitPosition(DirectX::SimpleMath::Vector3& position);
	// 左右移動できる限界を超えないようにする
	void ClampSidePosition(DirectX::SimpleMath::Vector3& position);

	// 突進
	void Rush();
	bool m_is_charging = false;	// チャージしているかどうか
	bool m_is_rushing = false;	// 突進しているかどうか
	float m_charge_time;		// チャージ時間計算用

	DirectX::SimpleMath::Vector3 debug_position{};
};