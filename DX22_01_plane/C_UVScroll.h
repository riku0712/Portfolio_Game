#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"

//
// UVスクロールコンポーネント
//

// オブジェクトのUVをスクロールさせるコンポーネント。

// 機能
// ・

// 前方宣言
class C_Draw;

class C_UVScroll : public ComponentInputter<ComponentType::UV_SCROLL>
{
public:
	explicit C_UVScroll(Object& owner) : ComponentInputter(owner) {}
	~C_UVScroll() override {}

	void Init() override;				// 初期化
	void Update() override;				// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	// X軸のスクロールの速度を設定
	void SetXScrollSpeed(float speed) { m_scroll_speed.x = speed; }
	// Y軸のスクロールの速度を設定
	void SetYScrollSpeed(float speed) { m_scroll_speed.y = speed; }

	void Start() { m_is_scroll = true; }	// 開始
	void Stop() { m_is_scroll = false; }	// 終了

private:
	C_Draw* m_c_draw;	// 描画コンポーネント

	DirectX::SimpleMath::Vector2 m_scroll_speed {};	// スクロールの速度
	bool m_is_scroll;								// スクロールするかどうか
};