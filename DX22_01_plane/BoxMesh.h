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
	void Init(DirectX::SimpleMath::Vector3 scale, DirectX::SimpleMath::Color color)
	{
		// サイズを保存
		m_lengthx = scale.x;
		m_lengthy = scale.y;
		m_lengthz = scale.z;


		// カラー値を保存
		m_color = color;

		// インデックスデータを作成
		CreateIndex();

		// 頂点データを作成
		CreateVertex();
	}

	// 頂点データ生成
	void CreateVertex() {
		// 頂点クリア
		m_vertices.clear();

		m_vertices.resize(12);
		m_vertices[0].position.x = -(m_lengthx / 2.0f);
		m_vertices[0].position.y = (m_lengthy / 2.0f);
		m_vertices[0].position.z = -(m_lengthz / 2.0f);

		m_vertices[1].position.x = (m_lengthx / 2.0f);
		m_vertices[1].position.y = (m_lengthy / 2.0f);
		m_vertices[1].position.z = -(m_lengthz / 2.0f);

		m_vertices[2].position.x = (m_lengthx / 2.0f);
		m_vertices[2].position.y = -(m_lengthy / 2.0f);
		m_vertices[2].position.z = -(m_lengthz / 2.0f);

		m_vertices[3].position.x = -(m_lengthx / 2.0f);
		m_vertices[3].position.y = -(m_lengthy / 2.0f);
		m_vertices[3].position.z = -(m_lengthz / 2.0f);

		m_vertices[4].position.x = -(m_lengthx / 2.0f);
		m_vertices[4].position.y = (m_lengthy / 2.0f);
		m_vertices[4].position.z = (m_lengthz / 2.0f);

		m_vertices[5].position.x = (m_lengthx / 2.0f);
		m_vertices[5].position.y = (m_lengthy / 2.0f);
		m_vertices[5].position.z = (m_lengthz / 2.0f);

		m_vertices[6].position.x = (m_lengthx / 2.0f);
		m_vertices[6].position.y = -(m_lengthy / 2.0f);
		m_vertices[6].position.z = (m_lengthz / 2.0f);

		m_vertices[7].position.x = -(m_lengthx / 2.0f);
		m_vertices[7].position.y = -(m_lengthy / 2.0f);
		m_vertices[7].position.z = (m_lengthz / 2.0f);

		for (int i = 0; i < 8; ++i) 
		{
			// 頂点カラー設定
			m_vertices[i].color = m_color;

			// ノーマライズ
			Normalize(m_vertices[i].position, m_vertices[i].normal);
		}
	}

	// インデックス生成
	void CreateIndex() 
	{
		struct FACE 
		{
			unsigned int idx[3];
		};

		// インデックスデータクリア
		m_indices.clear();

		// インデックスを生成
		FACE faces[12];

		faces[0].idx[0] = 0;		// 手前  ok
		faces[0].idx[1] = 1;
		faces[0].idx[2] = 2;

		faces[1].idx[0] = 2;
		faces[1].idx[1] = 3;
		faces[1].idx[2] = 0;

		faces[2].idx[0] = 5;		// 奥  ok
		faces[2].idx[1] = 4;
		faces[2].idx[2] = 7;

		faces[3].idx[0] = 7;
		faces[3].idx[1] = 6;
		faces[3].idx[2] = 5;

		faces[4].idx[0] = 4;		// 左側 ok
		faces[4].idx[1] = 0;
		faces[4].idx[2] = 7;

		faces[5].idx[0] = 0;
		faces[5].idx[1] = 3;
		faces[5].idx[2] = 7;

		faces[6].idx[0] = 1;		// 右側 ok
		faces[6].idx[1] = 5;
		faces[6].idx[2] = 6;

		faces[7].idx[0] = 1;
		faces[7].idx[1] = 6;
		faces[7].idx[2] = 2;

		faces[8].idx[0] = 0;		// 上側 ok
		faces[8].idx[1] = 4;
		faces[8].idx[2] = 1;

		faces[9].idx[0] = 4;
		faces[9].idx[1] = 5;
		faces[9].idx[2] = 1;

		faces[10].idx[0] = 3;		// 下側
		faces[10].idx[1] = 2;
		faces[10].idx[2] = 7;

		faces[11].idx[0] = 6;
		faces[11].idx[1] = 7;
		faces[11].idx[2] = 2;

		// インデックス登録
		for (int i = 0; i < 12; i++) 
		{
			m_indices.emplace_back(faces[i].idx[0]);
			m_indices.emplace_back(faces[i].idx[1]);
			m_indices.emplace_back(faces[i].idx[2]);
		}

	}


private:
	DirectX::SimpleMath::Color m_color;
	float m_lengthx = 0.0f;
	float m_lengthy = 0.0f;
	float m_lengthz = 0.0f;
};