#include "Object_kari.h"

// 初期化
void Object::Init()
{
	for (auto& [type, component] : m_components)
	{
		component->Init();
	}
	UniqueInit();
}

// 更新
void Object::Update()
{
	for (auto& [type, component] : m_components)
	{
		component->Update();
	}
	UniqueUpdate();
}

// Update完了後に更新
void Object::LateUpdate()
{
	for (auto& [type, component] : m_components)
	{
		component->LateUpdate();
	}
	UniqueLateUpdate();
}

// 時間停止を受けない更新
void Object::NonStopUpdate()
{
	for (auto& [type, component] : m_components)
	{
		component->NonStopUpdate();
	}
	UniqueNonStopUpdate();
}

// 終了
void Object::Uninit()
{
	UniqueUninit();
	for (auto& [type, component] : m_components)
	{
		component->Uninit();
	}
}