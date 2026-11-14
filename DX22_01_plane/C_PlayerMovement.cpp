#include <cassert>
#include <cmath>
#include <algorithm>
#include "C_PlayerMovement.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"
#include "C_HealthSystem.h"
#include "Object.h"
#include "input.h"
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

	m_player_status.rush_power = json_data.value("rush_power", 1.0f);
	m_player_status.charge_amount = 0.0f;
	m_player_status.charge_speed = json_data.value("charge_speed", 1.0f);

	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	m_c_draw = GetOwner().GetComponent<C_Draw>();
	assert(m_c_draw != nullptr);

	auto& debug = DebugManager::GetInstance();
	debug.SetDebugTarget(&m_speed_factor, "m_speed_factor");
	debug.SetDebugTarget(&m_player_status.max_speed, "m_player_status.max_speed");
	debug.SetDebugTarget(&m_dash_power, "m_DashPower");
	debug.SetDebugTarget(&m_charge_count, "m_ChargeCnt");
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
		// チャージ中は赤くしておく（デバッグ用）
		m_c_draw->SetColor(1.0f, 0.0f, 0.0f, 1.0f);
		m_speed_factor = (std::max)(0.0f, m_speed_factor - m_player_status.deceleration * delta_time);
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

	if (Input::GetInstance().GetKeyPress(TURN_LEFT_KEY) || Input::GetInstance().GetKeyPress(TURN_LEFT_ARROW))
	{
		rotation.y -= m_player_status.turning_speed * delta_time;
	}
	if (Input::GetInstance().GetKeyPress(TURN_RIGHT_KEY) || Input::GetInstance().GetKeyPress(TURN_RIGHT_ARROW))
	{
		rotation.y += m_player_status.turning_speed * delta_time;
	}

	m_c_transform->SetRotation(rotation);
}

// チャージ・ダッシュ
void C_PlayerMovement::Charge()
{
	const double delta_time = TimeManager::GetInstance().GetDeltaTime();

	m_is_charging = Input::GetInstance().GetKeyPress(CHARGE_KEY);

	if (m_is_charging)
	{
		m_charge_count += delta_time;
		if (m_charge_stacks < MAX_CHARGE_STACKS)
		{
			m_charge_stacks += 1.0f;
			m_charge_count = delta_time;
		}
	}
	else
	{
		if (m_charge_count > 0.0)
		{
			m_c_draw->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
 			m_dash_power = m_charge_stacks;
			m_is_dash = true;
		}
		m_charge_stacks = 0.0f;
		m_charge_count = 0.0;
		m_player_status.charge_amount = 0.0f;

		if (m_dash_power <= 0.0f)
		{
			m_is_dash = false;
			m_dash_power = 0.0f;
		}
		else
		{
			m_dash_power = (std::max)(0.0f, m_dash_power - 0.05f);
		}
	}
}

// 終了
void C_PlayerMovement::Uninit()
{
	DebugManager::GetInstance().DeleteDebugTarget(&m_is_charging);
	DebugManager::GetInstance().DeleteDebugTarget(&m_dash_power);
	DebugManager::GetInstance().DeleteDebugTarget(&m_charge_count);
}
