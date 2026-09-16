#pragma once
#include "Object.h"

//
// プレイヤー追跡カメラオブジェクトクラス
//

// プレイヤーを追跡するカメラのオブジェクト。

// 機能
// ・

class NCamera : public ObjectInputter<ObjectType::CAMERA>
{
public:
	explicit NCamera(ObjectID id) : ObjectInputter(id) {}
	~NCamera() = default;

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override;		// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override;	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了
};