//#include "ObjectManager.h"
//#include "Object.h"
//#include "Camera.h"
//
//ObjectManager::ObjectManager()
//{
//	m_ObjectEntrys.reserve(100);
//	m_FreeIndex.reserve(10);
//}
//
//ObjectManager::~ObjectManager()
//{
//}
//
//// オブジェクト削除
//void ObjectManager::DeleteObject(ObjectID id)
//{
//	// ID番号が存在しないのならば以下の処理を行わない
//	if (id.index >= m_ObjectEntrys.size())
//	{
//		return;
//	}
//
//	auto& objectEntry = m_ObjectEntrys[id.index];
//
//	// オブジェクトが存在していない
//	// または、再利用された回数が異なるのならば以下の処理を行わない
//	if (!objectEntry.object || objectEntry.generation != id.generation)
//	{
//		return;
//	}
//
//	// オブジェクト終了
//	objectEntry.object->Uninit();
//	// オブジェクト解放
//	objectEntry.object.reset();
//	// 再利用された回数を増やす
//	++objectEntry.generation;
//
//	// 再利用可能なID番号リストに追加
//	m_FreeIndex.emplace_back(id.index);
//}
//
//// オブジェクトをすべて削除
//void ObjectManager::DeleteAllObject()
//{
//	for (auto& oe : m_ObjectEntrys)
//	{
//		if (oe.object)
//		{
//			oe.object->Uninit();
//			oe.object.reset();
//		}
//	}
//
//	m_FreeIndex.clear();
//	m_ObjectEntrys.clear();
//}
//
//void ObjectManager::Update()
//{
//	for (auto& s : m_ObjectEntrys)
//	{
//		if (s.object)
//		{
//			s.object->Update();
//		}
//	}
//}
//
//void ObjectManager::Draw(Camera* camera)
//{
//	for (auto& s : m_ObjectEntrys)
//	{
//		if (s.object)
//		{
//			s.object->Draw(camera);
//		}
//	}
//}