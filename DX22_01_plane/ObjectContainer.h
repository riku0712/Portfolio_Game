#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include "Singleton.h"
#include "Object.h"

//
// オブジェクトコンテナ
//

// 全てのオブジェクトを保持する。

// 機能
// ・シングルトンの機能を持つ。
// ・生成されたオブジェクトを管理する。
// ・生成時、オブジェクトに被りのないIDを割り当てる。
// ・IDは以下の操作に使用する。
// 　・オブジェクトの取得。
// 　・オブジェクトの削除。
// ・全オブジェクトを取得、削除ができる。
// ・削除されたオブジェクトのIDは再利用される。（メモリの増加防止）

// オブジェクト管理用
struct ObjectSlot
{
	std::unique_ptr<Object> object{};
	uint32_t generation{};	// 再利用された回数
};

class ObjectContainer
{
	SINGLETON(ObjectContainer)
public:
	// オブジェクト削除
	void DeleteObject(ObjectID id);
	// オブジェクト全削除
	void DeleteAllObjects();

	// IDによるオブジェクト取得
	template<typename T> 
	T* GetObjectByID(ObjectID id) const
	{
		// TがObjectを継承しているか確認（そうでなければコンパイルエラー）
		static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

		// ID番号が存在しないのならば以下の処理を行わない
		if (id.index >= m_object_slots.size())
		{
			return nullptr;
		}

		const ObjectSlot& object_slot = m_object_slots[id.index];

		// 再利用された回数が異なるのならば以下の処理を行わない
		if (!object_slot.object || object_slot.generation != id.generation)
		{
			return nullptr;
		}

		return object_slot.object->GetAs<T>();
	}
	// IDによるオブジェクト取得（型不問）
	Object* GetObjectByID(ObjectID id) const
	{
		// ID番号が存在しないのならば以下の処理を行わない
		if (id.index >= m_object_slots.size())
		{
			return nullptr;
		}

		const ObjectSlot& object_slot = m_object_slots[id.index];

		// 再利用された回数が異なるのならば以下の処理を行わない
		if (!object_slot.object || object_slot.generation != id.generation)
		{
			return nullptr;
		}

		return object_slot.object.get();
	}

	// 型名によるオブジェクト取得
	template<typename T>
	std::vector<T*> GetObjectByType(ObjectType type) const
	{
		// TがObjectを継承しているか確認（そうでなければコンパイルエラー）
		static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

		std::vector<T*> get_object;	// 取得したオブジェクト
		for (const auto& slot : m_object_slots)
		{
			if (slot.object)
			{
				if (T* object = slot.object->GetAs<T>())
				{
					get_object.push_back(object);
				}
			}
		}
		return get_object;
	}

	// オブジェクト全取得
	const std::vector<ObjectSlot>& GetAllObjects();

	// オブジェクト追加
	template<typename T, typename... Args>
	ObjectID AddObject(Args&&... args)
	{
		// TがObjectを継承しているか確認（そうでなければコンパイルエラー）
		static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

		uint32_t free_index;	// 再利用可能なID番号
		// 再利用可能なID番号を捜索
		if (!m_free_index.empty())
		{
			// 再利用可能なID番号群の後ろからID番号を取得
			free_index = m_free_index.back();
			// 取得したID番号を削除
			m_free_index.pop_back();
		}
		else
		{
			// 再利用可能なID番号が存在しないならば、新たにID番号を作成
			free_index = static_cast<uint32_t>(m_object_slots.size());
			m_object_slots.emplace_back();
		}

		auto& object_slot = m_object_slots[free_index];
		ObjectID id{ free_index, object_slot.generation };	// IDを確定

		object_slot.object = std::make_unique<T>(id, std::forward<Args>(args)...); // idを渡して生成
		object_slot.object->Init();

		return id;
	}

private:
	ObjectContainer();
	~ObjectContainer() = default;

	std::vector<ObjectSlot> m_object_slots;	// オブジェクト管理用群
	std::vector<uint32_t> m_free_index;		// 再利用可能なID番号群
};