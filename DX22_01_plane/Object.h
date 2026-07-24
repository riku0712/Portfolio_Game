#pragma once
#include "Camera.h"
#include "C_Transform.h"
#include "Shader.h"
#include "Renderer.h"
#include "TimeManager.h"
#include "Collision.h"

enum class ObjectType
{
	PLAYER,
	ENEMY,
	TEXTURE2D,
	GROUND,
};

// Objectクラス
// すべてのオブジェクトの基底クラス
class Object {
protected:
	// トランスフォーム
	Transform m_Transform;
	// シェーダー（こいつ重いからどうにかするぞ）
	Shader m_Shader;
	// 当たり判定（立方体）
	Collision::AABB m_BoxCollision;

	// 死亡しているかどうか
	bool m_IsDead = false;

	// コンストラクタで型を保存
	explicit Object(ObjectType type)
		: m_type(type)
	{
	}

public:
	virtual ~Object() = default; // 仮想デストラクタ（※派生クラスのリソース解放のために必要）

	template <typename T>
	bool IsType() const 
	{ 
		return GetType() == T::StaticType;
	}

	template <typename T>
	T* GetPointer()
	{
		return IsType<T>() ? static_cast<T*>(this) : nullptr;
	}

	ObjectType GetType() const
	{
		return m_type;
	}

	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void Draw(Camera* cam) = 0;
	virtual void Uninit() = 0;

	// 位置取得
	DirectX::SimpleMath::Vector3 GetPosition() const { return m_Transform.position; }
	// 位置入力
	void SetPosition(DirectX::SimpleMath::Vector3 pos) { m_Transform.position = pos; }

	// 回転取得
	DirectX::SimpleMath::Vector3 GetRotation() const { return m_Transform.rotation; }
	// 回転入力
	void SetRotation(DirectX::SimpleMath::Vector3 rot) { m_Transform.rotation = rot; }

	// 大きさ取得
	DirectX::SimpleMath::Vector3 GetScale() const { return m_Transform.scale; }
	// 大きさ入力
	void SetScale(DirectX::SimpleMath::Vector3 sca) { m_Transform.scale = sca; }

	// 当たり判定取得
	Collision::AABB GetBoxCollision() const { return m_BoxCollision; }

	// 死亡しているかどうか取得
	bool GetIsDead() const { return m_IsDead; }

private:
	ObjectType m_type;
};

// 型設定用
template <typename Derived, ObjectType Type>
class ObjectImpl : public Object
{
public:
	static constexpr ObjectType StaticType = Type;

protected:
	ObjectImpl() : Object(Type) {}
};
