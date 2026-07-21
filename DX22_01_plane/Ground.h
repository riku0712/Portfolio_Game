#pragma once
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Camera.h"
#include "Shader.h"
#include "Texture.h"
#include "Object.h"
#include "Material.h"
#include "Transform.h"

class Ground :public Object
{
	// 頂点データ
	std::vector<VERTEX_3D> m_Vertices;

	//インデックスデータ
	std::vector<unsigned int> m_Indices;

	// 描画の為の情報（メッシュに関わる情報）
	IndexBuffer	 m_IndexBuffer; // インデックスバッファ
	VertexBuffer<VERTEX_3D>	m_VertexBuffer; // 頂点バッファ

	// 描画の為の情報（見た目に関わる部分）
	Shader m_Shader; // シェーダー

	// テクスチャ
	Texture m_Texture;
	std::unique_ptr<Material> m_Material;
	int m_Size_x = 0;
	int m_Size_z = 0;

public:
	static constexpr ObjectType StaticType = ObjectType::GROUND;
	Ground() : Object(ObjectType::GROUND) {} // デフォルトコンストラクタ
	virtual ~Ground() {} // 仮想デストラクタ

	void Init();
	void Update();
	void Draw(Camera* cam);
	void Uninit();

	std::vector<VERTEX_3D> GetVertices();
};
