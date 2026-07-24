#pragma once
#include "Object.h"
#include "MeshRenderer.h"
#include "PlayerStatus.h"

//
// テストオブジェクトクラス
//

// テスト用。

class TestObject : public ObjectInputter<ObjectType::TEST>
{
private:

public:
	explicit TestObject(ObjectID id) : ObjectInputter(id) {}
	~TestObject() = default;

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override;		// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override;	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了
};