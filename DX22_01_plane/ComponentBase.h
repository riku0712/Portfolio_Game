#pragma once

//
// コンポーネント基礎クラス
//

// コンポーネントを作成するための基底クラス。

// 機能
// ・コンポーネントのライフサイクルを定義する。
// ・所有者のオブジェクトへのアクセスを提供する。

// コンポーネントの型
enum class ComponentType
{
	TRANSFORM,
	DRAW,
	BOUNDING_BOX,
	BOUNDING_SPHERE,
	HEALTH_SYSTEM,
	PLAYER_MOVEMENT,
	TRACKING,
	FOLLOW,
	UV_SCROLL,

	CAMERA_SYSTEM,
};

// 前方宣言
class Object;

class ComponentBase
{
public:
	virtual ~ComponentBase() = default;

	// コピー、ムーブの禁止
	ComponentBase(const ComponentBase&) = delete;
	ComponentBase& operator=(const ComponentBase&) = delete;
	ComponentBase(ComponentBase&&) = delete;
	ComponentBase& operator=(ComponentBase&&) = delete;

	virtual void Init() = 0;			// 初期化
	virtual void Update() = 0;			// 更新
	virtual void LateUpdate() = 0;		// Update完了後に更新
	virtual void NonStopUpdate() = 0;	// 時間停止を受けない更新
	virtual void Uninit() = 0;			// 終了

	// 型取得
	ComponentType GetType() const { return m_type; }

protected:
	explicit ComponentBase(ComponentType type, Object& owner) : m_type(type), m_owner(&owner) {}

	// このコンポーネントの所有者を取得
	Object& GetOwner() { return *m_owner; }

private:
	Object* m_owner;		// このコンポーネントの所有者
	ComponentType m_type;	// 型名
};

// 型設定用
template <ComponentType type>
class ComponentInputter : public ComponentBase
{
public:
	static constexpr ComponentType Type = type;

protected:
	explicit ComponentInputter(Object& owner) : ComponentBase(type, owner) {}
};