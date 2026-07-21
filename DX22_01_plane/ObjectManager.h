//#pragma once
//#include <iostream>
//#include <vector>
//#include <queue>
//#include "Singleton.h"
//#include "Object.h"
//
//// 前方宣言
//class Camera;
//
//// オブジェクトのID
//struct ObjectID
//{
//	uint32_t index{0};		// ID番号
//	uint32_t generation{0};	// 再利用された回数
//};
//// オブジェクト管理用
//struct ObjectEntry
//{
//	std::unique_ptr<Object> object = nullptr;
//	uint32_t generation{0};	// 再利用された回数
//};
//
//// ObjectManagerクラス
//// ゲーム内すべてのオブジェクトを管理するクラス
//class ObjectManager
//{
//	SINGLETON(ObjectManager)
//public:
//	void DeleteObject(ObjectID id);		// オブジェクト削除
//	void DeleteAllObject();				// オブジェクトをすべて削除
//
//	// オブジェクトを追加
//	template<typename T, typename... Args> ObjectID AddObject(Args&&... args)
//	{
//		// TがObjectを継承しているか確認（そうでなければコンパイルエラー）
//		static_assert(std::is_base_of_v<Object, T>,"T must derive from Object");
//
//		uint32_t freeIndex;	// 再利用可能なID番号
//		// 再利用可能なID番号を捜索
//		if (!m_FreeIndex.empty())
//		{
//			// 再利用可能なID番号群の後ろからID番号を取得
//			freeIndex = m_FreeIndex.back();
//			// 取得したID番号を削除
//			m_FreeIndex.pop_back();
//		}
//		else
//		{
//			// 再利用可能なID番号が存在しないならば、新たにID番号を作成
//			freeIndex = static_cast<uint32_t>(m_ObjectEntrys.size());
//			m_ObjectEntrys.emplace_back();
//		}
//
//		auto& objectEntry = m_ObjectEntrys[freeIndex];
//
//		// オブジェクトを生成
//		objectEntry.object = std::make_unique<T>(std::forward<Args>(args)...);
//		objectEntry.object->Init();
//
//		// オブジェクトのIDを返す
//		return { freeIndex, objectEntry.generation };
//	}
//
//	// オブジェクトを取得
//	template<typename T> T* GetObjectPtr(ObjectID id) const
//	{
//		// TがObjectを継承しているか確認（そうでなければコンパイルエラー）
//		static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");
//
//		// ID番号が存在しないのならば以下の処理を行わない
//		if (id.index >= m_ObjectEntrys.size())
//		{
//			return nullptr;
//		}
//
//		const ObjectEntry& objectEntry = m_ObjectEntrys[id.index];
//
//		// 再利用された回数が異なるのならば以下の処理を行わない
//		if (objectEntry.generation != id.generation)
//		{
//			return nullptr;
//		}
//
//		return dynamic_cast<T*>(objectEntry.object.get());
//	}
//
//	void Update();
//	void Draw(Camera* camera);
//
//private:
//	ObjectManager();
//	~ObjectManager();
//
//	std::vector<ObjectEntry> m_ObjectEntrys;	// オブジェクト管理用群
//	std::vector<uint32_t> m_FreeIndex;			// 再利用可能なID番号群
//};