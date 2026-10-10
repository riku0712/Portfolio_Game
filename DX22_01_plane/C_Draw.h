#pragma once
#include <iostream>
#include <vector>
#include "ComponentBase.h"
#include "MeshRenderer.h"
#include "Renderer.h"
#include "Shader.h"

//
// 描画コンポーネント
//

// オブジェクトの描画を制御するコンポーネント。

// 機能
// ・所有者のトランスフォームを参照し、描画を行う。
// ・オブジェクトの種類に応じて、メッシュ・シェーダー・サブセット・テクスチャ・マテリアル一式を読み込む。

// 前方宣言
class C_Transform;
class Material;
class Texture;
class Camera;

// 描画時の色（初期は白）
namespace DrawColor
{
	inline constexpr DirectX::SimpleMath::Color WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };
	inline constexpr DirectX::SimpleMath::Color RED = { 1.0f, 0.0f, 0.0f, 1.0f };
	inline constexpr DirectX::SimpleMath::Color GREEN = { 0.0f, 1.0f, 0.0f, 1.0f };
	inline constexpr DirectX::SimpleMath::Color BLUE = { 0.0f, 0.0f, 1.0f, 1.0f };
}

class C_Draw : public ComponentInputter<ComponentType::DRAW>
{
public:
	explicit C_Draw(Object& owner) : ComponentInputter(owner) {}
	~C_Draw() override {};

	void Init() override;			// 初期化
	void Update() override {};		// 更新
	void LateUpdate() override {};	// Update完了後に更新
	void NonStopUpdate() override;	// 時間停止を受けない更新
	void Uninit() override {};		// 終了

	void SetColor(float r, float g, float b, float a);
	void SetColor(DirectX::SimpleMath::Color color);

	void SetUVOffset(float u, float v);
	void SetUV(int32_t index, float u, float v);
	void SetUVScale(float scale_u, float scale_v);

private:
	C_Transform* m_c_transform;	// トランスフォームコンポーネント

	Shader m_shader;				// シェーダー
	MeshRenderer m_mesh_renderer;	// 頂点バッファ・インデックスバッファ・インデックス数

	std::vector<std::shared_ptr<Material>> m_materials;	// マテリアル
	std::vector<SUBSET> m_subsets;						// サブセット
	std::vector<std::shared_ptr<Texture>> m_textures;	// テクスチャ

	Camera* m_camera;
};