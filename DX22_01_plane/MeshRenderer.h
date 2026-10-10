#pragma once
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Mesh.h"

class MeshRenderer {
protected:
	IndexBuffer				m_index_buffer;		// インデックスバッファ
	int32_t					m_index_num = 0;	// インデックス数
	std::vector<VERTEX_3D>	m_vertices;			// 頂点データ
	VertexBuffer<VERTEX_3D>	m_vertex_buffer;	// 頂点バッファ

public:
	void Init(Mesh& mesh);

	void SetColor(DirectX::SimpleMath::Color color);

	void SetUVOffset(float u, float v);
	void SetUV(int32_t index, float u, float v);
	void SetUVScale(float scale_u, float scale_v);

	// 描画前処理
	void BeforeDraw();

	// サブセット描画
	void DrawSubset(int32_t index_num, int32_t base_index, int32_t base_vertex_index);
};
