#pragma once
#include "Object.h"

//
// プレイヤーオブジェクトクラス
//

// プレイヤーを構成するオブジェクトクラス。

// 機能
// ・

class Player : public ObjectInputter<ObjectType::PLAYER>
{
public:
	explicit Player(ObjectID id) : ObjectInputter(id) {}
	~Player() = default;

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override;		// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override;	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了

private:

};