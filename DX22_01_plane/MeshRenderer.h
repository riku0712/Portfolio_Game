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
	virtual void Init(Mesh& mesh) 
	{
		m_vertices = mesh.GetVertices();
		m_vertex_buffer.Create(mesh.GetVertices());
		m_index_buffer.Create(mesh.GetIndices());
		m_index_num = static_cast<int32_t>(mesh.GetIndices().size());
	}

	void SetUVOffset(float u, float v)
	{
		for (auto& vertex : m_vertices)
		{
			vertex.uv.x += u;
			vertex.uv.y += v;
		}
		m_vertex_buffer.Modify(m_vertices);
	}

	void SetUV(int32_t index, float u, float v)
	{
		if (index >= m_vertices.size()) return;

		m_vertices[index].uv.x = u;
		m_vertices[index].uv.y = v;
		m_vertex_buffer.Modify(m_vertices);
	}

	void SetUVScale(float scale_u, float scale_v)
	{
		for (auto& vertex : m_vertices)
		{
			vertex.uv.x *= scale_u;
			vertex.uv.y *= scale_v;
		}
		m_vertex_buffer.Modify(m_vertices);
	}


	// 描画前処理
	virtual void BeforeDraw()
	{
		ID3D11DeviceContext* devicecontext = Renderer::GetDeviceContext();

		// トポロジーをセット（旧プリミティブタイプ）
		devicecontext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		m_vertex_buffer.SetGPU();	// 頂点バッファをセット
		m_index_buffer.SetGPU();	// インデックスバッファをセット
	}

	// サブセット描画
	virtual void DrawSubset(int32_t index_num, int32_t base_index, int32_t base_vertex_index )
	{
		Renderer::GetDeviceContext()->DrawIndexed(
			index_num,								// 描画するインデックス数（面数×３）
			base_index,								// 最初のインデックスバッファの位置
			base_vertex_index);						// 頂点バッファの最初から使う
	}

	// 描画
	virtual void Draw() 
	{
		BeforeDraw();	// 描画前処理

		Renderer::GetDeviceContext()->DrawIndexed(
			m_index_num,	// 描画するインデックス数（面数×３）
			0,				// 最初のインデックスバッファの位置
			0);				// 頂点バッファの最初から使う
	}
};
