#include "C_PlayerMovement.h"
#include "C_Transform.h"
#include "Object.h"
#include "input.h"

// 初期化
void C_PlayerMovement::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);
}

// Update完了後に更新
void C_PlayerMovement::LateUpdate()
{
	// 前進
	Transform transform = m_c_transform->GetTransform();

	if (Input::GetInstance().GetKeyPress('W'))
	{
		transform.position.z += -0.1f;
	}


	//左右移動
	if (Input::GetInstance().GetKeyPress('A') || Input::GetInstance().GetKeyPress(VK_LEFT))
	{
		transform.position.x += -0.1f;
	}
	if (Input::GetInstance().GetKeyPress('D') || Input::GetInstance().GetKeyPress(VK_RIGHT))
	{
		transform.position.x += 0.1f;
	}

	m_c_transform->SetTransform(transform);
}