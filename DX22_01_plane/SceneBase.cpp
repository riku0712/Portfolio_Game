#include "SceneBase.h"

SceneBase::SceneBase()
{
	ObjectID id = { 0,0 };	// 仮のID
	m_camera = std::make_unique<Camera>(id);
}