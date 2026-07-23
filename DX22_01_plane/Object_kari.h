#pragma once
#include <iostream>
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
	T* TryGetAs()
	{
		return IsType<T>() ? static_cast<T*>(this) : nullptr;
	}

	template <typename T>
	const T* TryGetAs() const
	{
		return IsType<T>() ? static_cast<const T*>(this) : nullptr;
	}

	// 型を取得
	ObjectType GetType() const
	{
		return m_type;
	}

	virtual void Init() = 0;			// 初期化
	virtual void Update() = 0;			// 更新
	virtual void LateUpdate() = 0;		// Update完了後に更新
	virtual void NonStopUpdate() = 0;	// 時間停止を受けない更新
	virtual void Uninit() = 0;			// 終了

protected:
	explicit Object(ObjectType type, ObjectID id) : m_type(type), m_id(id) {}

private:
	ObjectID m_id;		// このオブジェクトのID
	ObjectType m_type;	// 型名
};

// 型設定用
template <ObjectType type>
class ObjectInputter : public Object
{
public:
	static constexpr ObjectType Type = type;

protected:
	explicit ObjectInputter(ObjectID id) : Object(type, id) {}
};