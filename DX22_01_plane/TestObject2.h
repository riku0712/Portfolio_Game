#pragma once
#include "Object.h"

//
// テスト2オブジェクトクラス
//

// テスト用。

class TestObject2 : public ObjectInputter<ObjectType::TEST>
{
private:

public:
	explicit TestObject2(ObjectID id) : ObjectInputter(id) {}
	~TestObject2() = default;

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override;		// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override;	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了
};