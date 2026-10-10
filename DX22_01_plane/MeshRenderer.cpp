#include "MeshRenderer.h"

void MeshRenderer::Init(Mesh& mesh)
{
	m_vertices = mesh.GetVertices();
	m_vertex_buffer.Create(mesh.GetVertices());
	m_index_buffer.Create(mesh.GetIndices());
	m_index_num = static_cast<int32_t>(mesh.GetIndices().size());
}

void MeshRenderer::SetColor(DirectX::SimpleMath::Color color)
{
	for (auto& v : m_vertices)
	{
		v.color = color;
	}
	m_vertex_buffer.Modify(m_vertices);
}

void MeshRenderer::SetUVOffset(float u, float v)
{
	for (auto& vertex : m_vertices)
	{
		vertex.uv.x += u;
		vertex.uv.y += v;
	}
	m_vertex_buffer.Modify(m_vertices);
}

void MeshRenderer::SetUV(int32_t index, float u, float v)
{
	if (index >= m_vertices.size())
	{
		return;
	}

	m_vertices[index].uv.x = u;
	m_vertices[index].uv.y = v;
	m_vertex_buffer.Modify(m_vertices);
}

void MeshRenderer::SetUVScale(float scale_u, float scale_v)
{
	for (auto& vertex : m_vertices)
	{
		vertex.uv.x *= scale_u;
		vertex.uv.y *= scale_v;
	}
	m_vertex_buffer.Modify(m_vertices);
}

// 描画前処理
void MeshRenderer::BeforeDraw()
{
	ID3D11DeviceContext* devicecontext = Renderer::GetDeviceContext();

	// トポロジーをセット（旧プリミティブタイプ）
	devicecontext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	m_vertex_buffer.SetGPU();	// 頂点バッファをセット
	m_index_buffer.SetGPU();	// インデックスバッファをセット
}

// サブセット描画
void MeshRenderer::DrawSubset(int32_t index_num, int32_t base_index, int32_t base_vertex_index)
{
	Renderer::GetDeviceContext()->DrawIndexed(
		index_num,								// 描画するインデックス数（面数×３）
		base_index,								// 最初のインデックスバッファの位置
		base_vertex_index);						// 頂点バッファの最初から使う
}