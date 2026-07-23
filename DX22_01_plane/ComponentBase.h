#pragma once

//
// コンポーネント基礎クラス
//

// コンポーネントを作成するための基底クラス。

// 機能
// ・コンポーネントのライフサイクルを定義する。
// ・所有者のオブジェクトへのアクセスを提供する。

// 前方宣言
class Object;

class ComponentBase
{
public:
	ComponentBase(Object& owner) : m_owner(&owner) {}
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

protected:
	// このコンポーネントの所有者を取得
	Object& GetOwner() { return *m_owner; }

private:
	Object* m_owner;	// このコンポーネントの所有者
};