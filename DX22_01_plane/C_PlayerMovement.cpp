#include <fstream>
#include "C_PlayerMovement.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "Object.h"
#include "input.h"
#include "FileLoad.h"
#include "debug//DebugManager.h"

namespace
{
	inline constexpr float FORWARD_LIMIT = 100.0f;	// 前進できる限界
	inline constexpr float BACKWARD_LIMIT = 20.0f;	// 後退できる限界
	inline constexpr float SIDE_LIMIT = 120.0f;	// 左右移動できる限界
	inline constexpr float RETURN_SPEED = 0.01f;	// 初期座標に戻る速度

	// 前進キー
	inline constexpr int FORWARD_KEY = 'W';
	inline constexpr int FORWARD_ARROW_KEY = VK_UP;
	// 後退キー
	inline constexpr int BACK_KEY = 'S';
	inline constexpr int BACK_ARROW_KEY = VK_DOWN;
	// 左移動キー
	inline constexpr int LEFT_KEY = 'D';
	inline constexpr int LEFT_ARROW_KEY = VK_LEFT;
	// 右移動キー
	inline constexpr int RIGHT_KEY = 'A';
	inline constexpr int RIGHT_ARROW_KEY = VK_RIGHT;
	// 突進キー
	inline constexpr int RUSH_KEY = VK_SHIFT;
}

// 初期化
void C_PlayerMovement::Init()
{
	// プレイヤーのステータスをまとめたリストのファイルパス
	nlohmann::json json_data = FileLoad::LoadFileJSON("list/PlayerStatus.json");

	// プレイヤーのステータスを設定
	m_player_status.now_speed = 0.0f;										// 現在の速度（正=前進、負=後退）
	m_player_status.max_speed = json_data.value("max_speed", 0.0f);			// 最高速度
	m_player_status.acceleration = json_data.value("acceleration", 0.0f);	// 加速力
	m_player_status.rush_power = json_data.value("rush_power", 0.0f);		// 突進力
	m_player_status.charge_amount = 0.0f;									// チャージ量（最大100）
	m_player_status.charge_speed = json_data.value("charge_speed", 0.0f);	// チャージ速度

	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	// 所有者の描画コンポーネントを取得
	m_c_draw = GetOwner().GetComponent<C_Draw>();
	assert(m_c_draw != nullptr);

	DebugManager::GetInstance().SetDebugTarget(&debug_position.x, "player_x");
	DebugManager::GetInstance().SetDebugTarget(&debug_position.y, "player_y");
	DebugManager::GetInstance().SetDebugTarget(&debug_position.z, "player_z");

	DebugManager::GetInstance().SetDebugTarget(&m_player_status.now_speed,	"now_speed");
	DebugManager::GetInstance().SetDebugTarget(&m_player_status.max_speed,	"max_speed");
	DebugManager::GetInstance().SetDebugTarget(&m_player_status.acceleration, "acceleration");
	DebugManager::GetInstance().SetDebugTarget(&m_player_status.rush_power, "rush_power");
	DebugManager::GetInstance().SetDebugTarget(&m_player_status.charge_amount, "charge_amount");
	DebugManager::GetInstance().SetDebugTarget(&m_player_status.charge_speed, "charge_speed");

	DebugManager::GetInstance().SetDebugTarget(&m_forward_limit, "forward");
	DebugManager::GetInstance().SetDebugTarget(&m_backward_limit, "backward");
	DebugManager::GetInstance().SetDebugTarget(&m_init_position.z, "init_pos");
}

void C_PlayerMovement::Update()
{
	// 所有者の初期座標と、前進、後退ができる範囲を設定
	// コンポーネントの初期化時では所有者の座標が決まっていないため、
	// 更新時に一度だけ設定している

	if (!m_is_set_init_position)
	{
		m_init_position = m_c_transform->GetPosition();	// 初期座標を設定
		float init_z = m_init_position.z;				// 初期座標のZ座標

		m_forward_limit = init_z + FORWARD_LIMIT;	// 前進できる限界座標を設定
		m_backward_limit = init_z - BACKWARD_LIMIT;	// 後退できる限界座標を設定
		
		m_is_set_init_position = true;
	}
}

// Update完了後に更新
void C_PlayerMovement::LateUpdate()
{
	// 座標取得
	DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();

	Turn();							// 入力された方向に向ける

	ForwardSpeedUp();				// 前進の速度を上げる
	BackSpeedUp();					// 後退の速度を上げる

	Rush();							// 突進

	MoveForwardAndBack(position);	// 前後移動
	MoveLeftAndRight(position);		// 左右移動

	ReturnInitPosition(position);	// 初期座標へ戻す
	ClampSidePosition(position);	// 左右移動できる限界を超えないようにする

	// 座標設定
	m_c_transform->SetPosition(position);

	debug_position = position;
}

void C_PlayerMovement::Turn()
{
	bool is_forward = Input::GetInstance().GetKeyPress(FORWARD_KEY) || Input::GetInstance().GetKeyPress(FORWARD_ARROW_KEY);
	bool is_left = Input::GetInstance().GetKeyPress(LEFT_KEY) || Input::GetInstance().GetKeyPress(LEFT_ARROW_KEY);
	bool is_right = Input::GetInstance().GetKeyPress(RIGHT_KEY) || Input::GetInstance().GetKeyPress(RIGHT_ARROW_KEY);

	if (is_left)
	{
		if (is_forward)
		{

		}
	}
	if (is_right)
	{
		if (is_forward)
		{

		}
	}
}

// 前進の速度を上げる
void C_PlayerMovement::ForwardSpeedUp()
{
	// チャージ中は速度を上げることはできない
	if (m_is_charging)
	{
		return;
	}

	if (Input::GetInstance().GetKeyPress(FORWARD_KEY) || Input::GetInstance().GetKeyPress(FORWARD_ARROW_KEY))
	{
		m_player_status.now_speed += m_player_status.acceleration;
	}

	// 最高速度を超えないようにする
	if (m_player_status.now_speed > m_player_status.max_speed)
	{
		m_player_status.now_speed = m_player_status.max_speed;
	}
}

// 後退の速度を上げる
void C_PlayerMovement::BackSpeedUp()
{
	// チャージ中は速度を上げることはできない
	if (m_is_charging)
	{
		return;
	}

	if (Input::GetInstance().GetKeyPress(BACK_KEY) || Input::GetInstance().GetKeyPress(BACK_ARROW_KEY))
	{
		m_player_status.now_speed -= m_player_status.acceleration;
	}

	// 最低速度を超えないようにする
	if (-m_player_status.max_speed * 0.5f > m_player_status.now_speed)
	{
		m_player_status.now_speed = -m_player_status.max_speed * 0.5f;
	}
}

// 前後移動
void C_PlayerMovement::MoveForwardAndBack(DirectX::SimpleMath::Vector3& position)
{
	float speed;
	if (m_is_rushing)
	{
		speed = m_player_status.now_speed * 0.01f + m_player_status.rush_power * 0.01f;
	}
	else
	{
		speed = m_player_status.now_speed * 0.01f;
	}
	position.z += speed;
	if (position.z >= m_forward_limit)
	{
		position.z = m_forward_limit;
		m_player_status.now_speed = 0.0f;
	}
	if (position.z <= m_backward_limit)
	{
		position.z = m_backward_limit;
		m_player_status.now_speed = 0.0f;
	}
}

//左右移動
void C_PlayerMovement::MoveLeftAndRight(DirectX::SimpleMath::Vector3& position) const
{
	// チャージ中は左右移動はできない
	if (m_is_charging)
	{
		return;
	}

	float speed = m_player_status.max_speed * 0.0075f; // 左右移動の速度を設定
	if (Input::GetInstance().GetKeyPress(LEFT_KEY) || Input::GetInstance().GetKeyPress(LEFT_ARROW_KEY))
	{
		position.x += speed;
	}
	if (Input::GetInstance().GetKeyPress(RIGHT_KEY) || Input::GetInstance().GetKeyPress(RIGHT_ARROW_KEY))
	{
		position.x -= speed;
	}
}

// 初期座標へ戻す
void C_PlayerMovement::ReturnInitPosition(DirectX::SimpleMath::Vector3& position)
{
	// チャージ中は無視
	if (!m_is_charging)
	{
		// 前進、後退キーを押している間は戻さない
		bool is_forward = Input::GetInstance().GetKeyPress(FORWARD_KEY) || Input::GetInstance().GetKeyPress(FORWARD_ARROW_KEY);
		bool is_back = Input::GetInstance().GetKeyPress(BACK_KEY) || Input::GetInstance().GetKeyPress(BACK_ARROW_KEY);

		if (is_forward || is_back)
		{
			return;
		}
	}

	// 現在の座標から初期座標に徐々に戻す
	float diff = m_init_position.z - position.z;
	position.z += diff * RETURN_SPEED;

	// プレイヤーの現在速度を0にしておくことで
	// 加速によって初期座標からズレないようにする
	m_player_status.now_speed = 0.0f;
}

// 左右移動できる限界を超えないようにする
void C_PlayerMovement::ClampSidePosition(DirectX::SimpleMath::Vector3& position)
{
	if (position.x > SIDE_LIMIT)
	{
		position.x = SIDE_LIMIT;
	}
	if (position.x < -SIDE_LIMIT)
	{
		position.x = -SIDE_LIMIT;
	}
}

// 突進
void C_PlayerMovement::Rush()
{
	if (m_is_rushing)
	{
		--m_player_status.charge_amount;
		if (m_player_status.charge_amount <= 0)
		{
			m_player_status.charge_amount = 0;
			m_is_rushing = false;
		}
		return;
	}

	bool is_charge = Input::GetInstance().GetKeyPress(RUSH_KEY);

	if (is_charge)
	{
		m_is_charging = true;

		m_c_draw->SetColor(DrawColor::RED);
		if (m_player_status.charge_amount >= 100)
		{
			return;
		}
		++m_player_status.charge_amount;
	}
	else if (m_is_charging)
	{
		m_c_draw->SetColor(DrawColor::WHITE);
		m_is_rushing = true;
		m_is_charging = false;
	}
}