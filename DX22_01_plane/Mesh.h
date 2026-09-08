#pragma once
#include <vector>
#include "renderer.h"

//
// メッシュ基底クラス
//

// メッシュを作成するための基底クラス。

// 機能
// ・メッシュを構成する頂点データを管理する。
// ・頂点データを取得できる。
// ・インデックスデータを取得できる。

class Mesh 
{
public:
	// 頂点データ取得
	const std::vector<VERTEX_3D>& GetVertices() {
		return m_vertices;
	}

	// インデックスデータ取得
	const std::vector<uint32_t>& GetIndices() {
		return m_indices;
	}

protected:
	std::vector<VERTEX_3D>	m_vertices;		// 頂点座標群
	std::vector<uint32_t>	m_indices;		// インデックスデータ群

};

