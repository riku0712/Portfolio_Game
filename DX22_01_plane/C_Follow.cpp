#include "C_Follow.h"
#include "C_Transform.h"
#include "ObjectContainer.h"
#include "TimeManager.h"

// 初期化
void C_Follow::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);
}

// Update完了後に更新
void C_Follow::LateUpdate()
{
	if (m_is_follow)
	{
		// 対象を取得
		Object* target = ObjectContainer::GetInstance().GetObjectByID(m_target_id);
		// 存在しなければ尾行しない
		if (target == nullptr)
		{
			return;
		}

		// 対象のトランスフォームコンポーネントを取得
		C_Transform* target_transform_component = target->GetComponent<C_Transform>();
		// 存在しなければ尾行しない
		if (target_transform_component == nullptr)
		{
			return;
		}

		// このオブジェクトのトランスフォーム
		Transform transform = m_c_transform->GetTransform();
		// 対象のトランスフォーム
		const Transform target_transform = target_transform_component->GetTransform();

		// このオブジェクトから対象への方向ベクトル
		DirectX::SimpleMath::Vector3 direction 
			= (target_transform.position + m_distance) - transform.position;

		// 対象に近すぎる場合は尾行しない
		constexpr float epsilon = 0.01f;
		if (direction.LengthSquared() < epsilon)
		{
			return;
		}

		const float delta_time = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム

		// 接近中の座標を作成
		float alpha = 1.0f - std::exp(-m_follow_speed * delta_time);
		DirectX::SimpleMath::Vector3 new_position = transform.position + direction * alpha;

		// 座標を更新
		m_c_transform->SetPosition(new_position);
	}
}