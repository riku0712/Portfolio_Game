#include "ObjectContainer.h"
#include "Object.h"

ObjectContainer::ObjectContainer()
{
	m_object_slots.reserve(100);
	m_free_index.reserve(10);
}

ObjectContainer::~ObjectContainer()
{
}

// オブジェクト削除
void ObjectContainer::DeleteObject(ObjectID id)
{
	// ID番号が存在しないのならば以下の処理を行わない
	if (id.index >= m_object_slots.size())
	{
		return;
	}

	auto& objectEntry = m_object_slots[id.index];

	// オブジェクトが存在していない
	// または、再利用された回数が異なるのならば以下の処理を行わない
	if (!objectEntry.object || objectEntry.generation != id.generation)
	{
		return;
	}

	// オブジェクト終了
	objectEntry.object->Uninit();
	// オブジェクト解放
	objectEntry.object.reset();
	// 再利用された回数を増やす
	++objectEntry.generation;

	// 再利用可能なID番号リストに追加
	m_free_index.emplace_back(id.index);
}

// オブジェクト全削除
void ObjectContainer::DeleteAllObjects()
{
	for (auto& oe : m_object_slots)
	{
		if (oe.object)
		{
			oe.object->Uninit();
			oe.object.reset();
		}
	}

	m_free_index.clear();
	m_object_slots.clear();
}

// オブジェクト全取得
const std::vector<ObjectSlot>& ObjectContainer::GetAllObjects() const
{
	return m_object_slots;
}