#include "CardMesh.h"

void CardMesh::Init(DirectX::SimpleMath::Vector2 scale)
{
	// サイズを保存
	m_lengthx = scale.x;
	m_lengthy = scale.y;

	// インデックスデータを作成
	CreateIndex();

	// 頂点データを作成
	CreateVertex();
}

// 頂点データ生成
void CardMesh::CreateVertex()
{
	// 頂点クリア
	m_vertices.clear();

	m_vertices.resize(4);
	m_vertices[0].position.x = -(m_lengthx / 2.0f);
	m_vertices[0].position.y = (m_lengthy / 2.0f);

	m_vertices[1].position.x = (m_lengthx / 2.0f);
	m_vertices[1].position.y = (m_lengthy / 2.0f);

	m_vertices[2].position.x = (m_lengthx / 2.0f);
	m_vertices[2].position.y = -(m_lengthy / 2.0f);

	m_vertices[3].position.x = -(m_lengthx / 2.0f);
	m_vertices[3].position.y = -(m_lengthy / 2.0f);

	m_vertices[0].uv = { 0.0f, 0.0f };
	m_vertices[1].uv = { 1.0f, 0.0f };
	m_vertices[2].uv = { 1.0f, 1.0f };
	m_vertices[3].uv = { 0.0f, 1.0f };

	const DirectX::SimpleMath::Vector3 normal = { 0.0f, 0.0f, -1.0f };

	for (int i = 0; i < 4; ++i)
	{
		m_vertices[i].color = { 1.0f, 1.0f, 1.0f, 1.0f };
		m_vertices[i].normal = normal;
	}
}

void CardMesh::CreateIndex()
{
	m_indices.clear();

	m_indices.emplace_back(0);
	m_indices.emplace_back(1);
	m_indices.emplace_back(2);

	m_indices.emplace_back(0);
	m_indices.emplace_back(2);
	m_indices.emplace_back(3);
}