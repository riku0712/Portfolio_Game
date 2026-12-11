#include <cassert>
#include <cmath>
#include <algorithm>
#include "C_PlayerMovement.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"
#include "C_HealthSystem.h"
#include "Object.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "FileLoad.h"
#include "SoundManager.h"
#include "SoundData.h"
#include "debug//DebugManager.h"

namespace
{
	inline constexpr int TURN_LEFT_KEY = 'A';
	inline constexpr int TURN_LEFT_ARROW = VK_LEFT;
	inline constexpr int TURN_RIGHT_KEY = 'D';
	inline constexpr int TURN_RIGHT_ARROW = VK_RIGHT;
	inline constexpr int CHARGE_KEY = VK_SPACE;
}

// 初期化
void C_PlayerMovement::Init()
{
	const nlohmann::json json_data = FileLoad::LoadFileJSON("list/PlayerStatus.json");

	m_player_status.now_speed = 0.0f;
	m_player_status.max_speed = json_data.value("max_speed", 1.0f);
	m_player_status.acceleration = json_data.value("acceleration", 1.0f);
	m_player_status.deceleration = json_data.value("deceleration", 1.0f);
	m_player_status.turning_speed = json_data.value("turning_speed", 1.0f);
	m_player_status.charge_speed = json_data.value("charge_speed", 1.0f);
	m_charge_stacks = 0.0f;
	m_dash_speed = 0.0f;

	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	m_c_draw = GetOwner().GetComponent<C_Draw>();
	assert(m_c_draw != nullptr);

	auto& debug = DebugManager::GetInstance();
	debug.SetDebugTarget(&m_speed_factor, "m_speed_factor");
	debug.SetDebugTarget(&m_player_status.max_speed, "m_player_status.max_speed");
	debug.SetDebugTarget(&m_dash_power, "m_DashPower");
	debug.SetDebugTarget(&m_charge_stacks, "m_ChargeAmount");
}

// Update完了後に更新
void C_PlayerMovement::LateUpdate()
{
	Charge();
	GoForward();
	Turn();
}

// 前進
void C_PlayerMovement::GoForward()
{
	const float delta_time = static_cast<float>(TimeManager::GetInstance().GetDeltaTime());

	const float yaw = DirectX::XMConvertToRadians(m_c_transform->GetRotation().y);
	const float dir_x = std::sin(yaw);
	const float dir_z = std::cos(yaw);

	if (m_is_charging)
	{
		m_speed_factor = m_speed_factor * (1.0f - m_charge_stacks);
	}
	else if (m_dash_speed > 0.0f)
	{
		// チャージ量に応じた速度でダッシュし、通常速度まで減速する。
		m_speed_factor = (std::max)(m_player_status.max_speed, m_dash_speed);
		m_dash_speed = (std::max)(m_player_status.max_speed, m_dash_speed - m_player_status.deceleration * delta_time);
	}
	else
	{
		m_speed_factor = (std::min)(m_player_status.max_speed, m_speed_factor + m_player_status.acceleration * delta_time);
	}

	DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();
	position.x -= dir_x * m_speed_factor;
	position.z -= dir_z * m_speed_factor;
	m_c_transform->SetPosition(position);
}

// 旋回
void C_PlayerMovement::Turn()
{
	const float delta_time = static_cast<float>(TimeManager::GetInstance().GetDeltaTime());

	DirectX::SimpleMath::Vector3 rotation = m_c_transform->GetRotation();

	if (InputManager::GetInstance().GetKeyPress(TURN_LEFT_KEY) || InputManager::GetInstance().GetKeyPress(TURN_LEFT_ARROW))
	{
		rotation.y -= m_player_status.turning_speed * delta_time;
	}
	if (InputManager::GetInstance().GetKeyPress(TURN_RIGHT_KEY) || InputManager::GetInstance().GetKeyPress(TURN_RIGHT_ARROW))
	{
		rotation.y += m_player_status.turning_speed * delta_time;
	}

	m_c_transform->SetRotation(rotation);
}

// チャージ・ダッシュ
void C_PlayerMovement::Charge()
{
	const float delta_time = static_cast<float>(TimeManager::GetInstance().GetDeltaTime());
	const bool was_charging = m_is_charging;
	const bool is_key_down = InputManager::GetInstance().GetKeyPress(CHARGE_KEY);

	if (is_key_down)
	{
		m_is_charging = true;
		m_charge_stacks = (std::min)(1.0f, m_charge_stacks + (std::max)(0.0f, m_player_status.charge_speed) * delta_time);
		return;
	}

	m_is_charging = false;
	if (was_charging && m_charge_stacks > 0.0f)
	{
		m_dash_power = m_charge_stacks;
		m_dash_speed = m_player_status.max_speed * (1.0f + m_dash_power);
		m_is_dash = true;
	}
	m_charge_stacks = 0.0f;

	if (m_is_dash && m_dash_speed <= m_player_status.max_speed)
	{
		m_is_dash = false;
		m_dash_power = 0.0f;
	}
}

// 終了
void C_PlayerMovement::Uninit()
{
	DebugManager::GetInstance().DeleteDebugTarget(&m_is_charging);
	DebugManager::GetInstance().DeleteDebugTarget(&m_dash_power);
	DebugManager::GetInstance().DeleteDebugTarget(&m_charge_count);
}
