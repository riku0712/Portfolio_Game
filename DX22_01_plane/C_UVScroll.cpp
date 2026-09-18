#include "C_UVScroll.h"
#include "Object.h"
#include "C_Draw.h"

// 初期化
void C_UVScroll::Init()
{
	// 所有者の描画コンポーネントを取得
	m_c_draw = GetOwner().GetComponent<C_Draw>();
	assert(m_c_draw != nullptr);
}

// 更新
void C_UVScroll::Update()
{
	if (m_is_scroll)
	{
		m_c_draw->SetUVOffset(m_scroll_speed.x, m_scroll_speed.y);
	}
}