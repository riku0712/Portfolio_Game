#pragma once
#include "Mesh.h"
#include <simplemath.h>

//
// 板メッシュクラス
//

// 板メッシュを作成するためのクラス。

// 機能
// ・指定した大きさの板メッシュを生成する。

class CardMesh : public Mesh 
{
public:
	// 初期化（メッシュ作成）
	void Init(DirectX::SimpleMath::Vector2 scale);

private:
	// 頂点データ生成
	void CreateVertex();
	// インデックス生成
	void CreateIndex();

	float m_lengthx = 0.0f;
	float m_lengthy = 0.0f;
};