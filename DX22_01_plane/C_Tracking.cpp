#include <cassert>
#include <iostream>
#include "C_Tracking.h"
#include "C_Transform.h"
#include "ObjectContainer.h"

// 初期化
void C_Tracking::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);
}

// 更新
void C_Tracking::Update()
{
	if (m_is_tracking)
	{
		// 対象を取得
		Object* target = ObjectContainer::GetInstance().GetObjectByID(m_target_id);
		// 存在しなければ追視しない
		if (target == nullptr)
		{
			return;
		}

		// 対象のトランスフォームコンポーネントを取得
		C_Transform* target_c_transform = target->GetComponent<C_Transform>();
		// 存在しなければ追視しない
		if (target_c_transform == nullptr)
		{
			return;
		}

		// このオブジェクトの座標
		DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();

		// 対象の座標
		DirectX::SimpleMath::Vector3 target_position = target_c_transform->GetPosition();
		target_position += m_offset;

		// このオブジェクトから対象への方向ベクトル
		DirectX::SimpleMath::Vector3 direction = target_position - position;

		// 対象に近すぎる場合は追視しない
		constexpr float epsilon = 0.001f;
		if (direction.LengthSquared() < epsilon)
		{
			return;
		}

		// 左右
		const float yaw = std::atan2(direction.x, direction.z);
		// 上下
		const float horizontal_distance = std::sqrt(direction.x * direction.x + direction.z * direction.z);
		const float pitch = -std::atan2(direction.y, horizontal_distance);

		DirectX::SimpleMath::Vector3 rotation = m_c_transform->GetRotation();

		// 計算した向きを設定
		rotation.y = yaw;
		rotation.x = pitch;

		// 向きを更新
		m_c_transform->SetRotation(rotation);
	}
}