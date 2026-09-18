#pragma once
#include "Object.h"

//
// 床オブジェクトクラス
//

// 床を構成するオブジェクトクラス。

// 機能
// ・

class Floor : public ObjectInputter<ObjectType::STAGE_FLOOR>
{
public:
	explicit Floor(ObjectID id) : ObjectInputter(id) {}
	~Floor() = default;

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override;		// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override;	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了

private:
};