#pragma once
#include "Camera.h"
#include "Transform.h"
#include "Shader.h"
#include "Renderer.h"
#include "TimeManager.h"
#include "Collision.h"

enum class ObjectType
{
	PLAYER,
	ZOMBIE,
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

	explicit Object(ObjectType type)
		: m_type(type)
	{
	}

public:
	virtual ~Object() = default; // 仮想デストラクタ（※派生クラスのリソース解放のために必要）

	ObjectType GetType() const
	{
		return m_type;
	}

	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void Draw(Camera* cam) = 0;
	virtual void Uninit() = 0;

	// 位置取得
	DirectX::SimpleMath::Vector3 GetPosition() const { return m_Transform.pos; }
	// 位置入力
	void SetPosition(DirectX::SimpleMath::Vector3 pos) { m_Transform.pos = pos; }

	// 回転取得
	DirectX::SimpleMath::Vector3 GetRotation() const { return m_Transform.rot; }
	// 回転入力
	void SetRotation(DirectX::SimpleMath::Vector3 rot) { m_Transform.rot = rot; }

	// 大きさ取得
	DirectX::SimpleMath::Vector3 GetScale() const { return m_Transform.sca; }
	// 大きさ入力
	void SetScale(DirectX::SimpleMath::Vector3 sca) { m_Transform.sca = sca; }

	// 当たり判定取得
	Collision::AABB GetBoxCollision() const { return m_BoxCollision; }

	// 死亡しているかどうか取得
	bool GetIsDead() const { return m_IsDead; }

private:
	ObjectType m_type;
};
