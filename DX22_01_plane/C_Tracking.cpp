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
		C_Transform* targetTransformComponent = target->GetComponent<C_Transform>();
		// 存在しなければ追視しない
		if (targetTransformComponent == nullptr)
		{
			return;
		}

		// このオブジェクトのトランスフォーム
		Transform transform = m_c_transform->GetTransform();
		// 対象のトランスフォーム
		Transform target_transform = targetTransformComponent->GetTransform();
		target_transform.position += m_offset;

		// このオブジェクトから対象への方向ベクトル
		DirectX::SimpleMath::Vector3 direction = target_transform.position - transform.position;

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

		// 計算した向きを設定
		transform.rotation.y = yaw;
		transform.rotation.x = pitch;

		// 向きを更新
		m_c_transform->SetRotation(transform.rotation);
	}
}