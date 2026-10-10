#pragma once
#include "Mesh.h"
#include <simplemath.h>

//
// ボックスメッシュクラス
//

// ボックスメッシュを作成するためのクラス。

// 機能
// ・指定した大きさのボックスメッシュを生成する。

class BoxMesh : public Mesh 
{
	// 法線ベクトルを計算
	// 頂点座標をノーマライズ
	void Normalize(DirectX::SimpleMath::Vector3 vec, DirectX::SimpleMath::Vector3& Normal) 
	{
		vec.Normalize();
		Normal = vec;
	}

public:
	// 初期化（メッシュ作成）
	void Init(DirectX::SimpleMath::Vector3 scale);

private:
	// 頂点データ生成
	void CreateVertex();
	// インデックス生成
	void CreateIndex();

	float m_lengthx = 0.0f;
	float m_lengthy = 0.0f;
	float m_lengthz = 0.0f;
};