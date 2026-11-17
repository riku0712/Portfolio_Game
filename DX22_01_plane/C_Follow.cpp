#include "C_Follow.h"
#include "C_Transform.h"
#include "ObjectContainer.h"
#include "TimeManager.h"
#include "debug//DebugManager.h"

// 初期化
void C_Follow::Init()
{
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);

	auto& debug = DebugManager::GetInstance();
	debug.SetDebugTarget(&m_use_target_rotation, "use_target_rotation");
}

// Update完了後に更新
void C_Follow::LateUpdate()
{
	if (m_is_follow)
	{
		Object* target = ObjectContainer::GetInstance().GetObjectByID(m_target_id);
		if (target == nullptr)
		{
			return;
		}

		C_Transform* target_c_transform = target->GetComponent<C_Transform>();
		if (target_c_transform == nullptr)
		{
			return;
		}

		DirectX::SimpleMath::Vector3 position = m_c_transform->GetPosition();
		DirectX::SimpleMath::Vector3 target_position = target_c_transform->GetPosition();

		DirectX::SimpleMath::Vector3 goal_position;
		DirectX::SimpleMath::Vector3 offset = m_offset;
		if (m_use_target_rotation)
		{
			// m_offsetを対象の向きで回転させる
			DirectX::SimpleMath::Matrix target_matrix = target_c_transform->GetMatrix();
			// Y軸180度を掛けて前後左右を揃える（180度反転させる）
			const DirectX::SimpleMath::Matrix flip = DirectX::SimpleMath::Matrix::CreateRotationY(DirectX::XM_PI);
			offset = DirectX::SimpleMath::Vector3::TransformNormal(m_offset, flip * target_matrix);
		}
		goal_position = target_position + offset;

		// このオブジェクトから追尾先への方向ベクトル
		DirectX::SimpleMath::Vector3 direction = goal_position - position;

		// 追尾先に近すぎる場合は尾行しない
		constexpr float epsilon = 0.01f;
		if (direction.LengthSquared() < epsilon)
		{
			return;
		}

		const float delta_time = TimeManager::GetInstance().GetDeltaTime();

		// 接近中の座標を作成
		float alpha = 1.0f - std::exp(-m_follow_speed * delta_time);	// フレームレート非依存の指数減衰補間
		DirectX::SimpleMath::Vector3 new_position = position + direction * alpha;

		// 座標を更新
		m_c_transform->SetPosition(new_position);
	}
}