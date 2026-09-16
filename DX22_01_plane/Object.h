#pragma once
#include <iostream>
#include <unordered_map>
#include "ComponentBase.h"

//
// オブジェクト基礎クラス
//

// オブジェクトを作成するための基底クラス。

// 機能
// ・オブジェクトのライフサイクルを定義する。
// ・オブジェクトの型を判別できる。
// ・型安全なダウンキャストを提供する。
// ・コンポーネントを持つ。

// 注意点
// ・派生クラスは「ObjectInputter<ObjectType::対応する型>」を継承すること。
// 例：class Player : public ObjectInputter<ObjectType::PLAYER>

// オブジェクトの型
enum class ObjectType
{
	// テスト用
	TEST,
	
	// プレイヤー
	PLAYER,

	// エネミー関連
	ENEMY,
	WEAK_POINT,
	BULLET,

	// ステージ関連
	STAGE_GROUND,
	STAGE_WALL,

	// エフェクト
	EFFECT,

	// カメラ
	CAMERA,

	// UI関係
	UI_BUTTON,
	UI_HEALTH,
	UI_SPEED_METER,
	UI_SCORE,
};

// オブジェクトのID
struct ObjectID
{
	uint32_t index{};		// ID番号
	uint32_t generation{};	// 再利用された回数
};

class Object
{
public:
	virtual ~Object() = default;

	// 型が一致しているかどうか
	template <typename T>
	bool IsType() const
	{
		return GetType() == T::Type;
	}

	// 指定の型として取得
	// もし、型が違えばnullptrを返す
	template <typename T>
	T* GetAs()
	{
		return IsType<T>() ? static_cast<T*>(this) : nullptr;
	}
	template <typename T>
	const T* GetAs() const
	{
		return IsType<T>() ? static_cast<const T*>(this) : nullptr;
	}

	// コンポーネント取得
	template <typename T>
	T* GetComponent()
	{
		auto it = m_components.find(T::Type);
		if (it == m_components.end())
		{
			return nullptr;
		}
		return static_cast<T*>(it->second.get());
	}
	template <typename T>
	const T* GetComponent() const
	{
		auto it = m_components.find(T::Type);
		if (it == m_components.end())
		{
			return nullptr;
		}
		return static_cast<const T*>(it->second.get());
	}

	// 型取得
	ObjectType GetType() const
	{
		return m_type;
	}

	// このオブジェクトのIDを取得
	const ObjectID& GetID() const { return m_id; }

	void Init();			// 初期化
	void Update();			// 更新
	void LateUpdate();		// Update完了後に更新
	void NonStopUpdate();	// 時間停止を受けない更新
	void Uninit();			// 終了

protected:
	virtual void UniqueInit() = 0;				// オブジェクトごとの初期化
	virtual void UniqueUpdate() = 0;			// オブジェクトごとの更新
	virtual void UniqueLateUpdate() = 0;		// オブジェクトごとのUpdate完了後に更新
	virtual void UniqueNonStopUpdate() = 0;		// オブジェクトごとの時間停止を受けない更新
	virtual void UniqueUninit() = 0;			// オブジェクトごとの終了

	explicit Object(ObjectType type, ObjectID id) : m_type(type), m_id(id) {}

	// コンポーネント追加
	// 既に同じ型のコンポーネントが存在する場合は追加せず、nullptrを返す
	template <typename T>
	T* AddComponent()
	{
		// TがComponentBaseを継承しているか確認（そうでなければコンパイルエラー）
		static_assert(std::is_base_of<ComponentBase, T>::value, "T must derive from ComponentBase");

		// 既に同種のコンポーネントが存在するかどうか
		if (m_components.find(T::Type) != m_components.end())
		{
			return nullptr;
		}

		auto component = std::make_unique<T>(*this);	// このオブジェクトを所有者に設定
		T* p_component = component.get();
		m_components.emplace(T::Type, std::move(component));
		p_component->Init();
		return p_component;
	}

private:
	ObjectID m_id;		// このオブジェクトのID
	ObjectType m_type;	// 型名

	// このオブジェクトに含まれるコンポーネント
	std::unordered_map<ComponentType, std::unique_ptr<ComponentBase>> m_components;
};

// 型設定用
// vector<std::unique_ptr<Object>>にまとめて入れられるようにするため、挟ませている。
template <ObjectType type>
class ObjectInputter : public Object
{
public:
	// コンパイル時に決まるため、変更不可
	static constexpr ObjectType Type = type;

protected:
	explicit ObjectInputter(ObjectID id) : Object(type, id) {}
};