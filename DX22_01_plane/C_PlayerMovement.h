#pragma once
#include <SimpleMath.h>
#include <cstdint>
#include "ComponentBase.h"

//
// プレイヤー動作コンポーネント
//

// プレイヤーの動作を持たせるコンポーネント。

// 機能
// ・前進(W/↑)  : 指定速度まで徐々に加速。キーを離すと徐々に減速して停止
// ・後退(S/↓)  : 指定速度まで徐々に後退加速。キーを離すと徐々に減速して停止
// ・旋回(A,D/←→): 回転の開始・終了に加減速をつけて滑らかに旋回
// ・溜め・突進(SPACE): 押している間は急減速して停止し、その場でエネルギーを溜める。
//                      離した瞬間、溜めた量に応じた速度で向いている方向へ一気に加速

// 前方宣言
class C_Transform;
class C_Draw;

// プレイヤーのステータスをまとめた構造体
struct PlayerStatus
{
	float now_speed;		// 現在の速度（正=前進、負=後退）
	float max_speed;		// 最高速度
	float acceleration;		// 加速力
	float deceleration;		// 減速力（キーを離したときなど）
	float turning_speed;	// 旋回速度
	float charge_speed;		// チャージ速度
};

class C_PlayerMovement : public ComponentInputter<ComponentType::PLAYER_MOVEMENT>
{
public:
	explicit C_PlayerMovement(Object& owner) : ComponentInputter(owner) {}
	~C_PlayerMovement() override {};

	void Init() override;				// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override;			// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override;				// 終了

	// チャージ中かどうか（UIや他のゲーム処理から参照）
	bool GetIsCharging() const { return m_is_charging; }

private:
	C_Transform* m_c_transform = nullptr;	// トランスフォームコンポーネント
	C_Draw* m_c_draw = nullptr;				// 描画コンポーネント

	PlayerStatus m_player_status{};			// プレイヤーのステータス

	bool m_is_charging = false;		// チャージしているかどうか
	bool m_is_rushing = false;		// 突進しているかどうか
	bool m_is_dash = false;			// ダッシュ中か
	double m_charge_count = 0.0;	// チャージ経過時間
	float m_charge_stacks = 0.0f;	// 溜めた量
	float m_dash_power = 0.0f;		// ダッシュ力
	float m_dash_speed = 0.0f;		// ダッシュ中の速度
	float m_speed_factor = 0.0f;	// チャージ中の速度倍率

	// 旋回
	void Turn();
	// 前進とチャージ中の減速
	void GoForward();
	// チャージ
	void Charge();
	// 範囲外判定

	DirectX::SimpleMath::Vector3 debug_position{};
};
