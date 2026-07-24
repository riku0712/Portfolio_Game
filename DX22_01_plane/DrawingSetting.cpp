#include "DrawingSetting.h"
#include "StaticMesh.h"
#include "Camera.h"
#include "Shader.h"
#include "MeshRenderer.h"
#include "Texture.h"

namespace drawingSetting
{
	// スタティックメッシュ設定
	StaticMesh SetStaticMesh(std::u8string modelFile, std::string texDirectory)
	{
		// メッシュ読み込み
		StaticMesh staticmesh;

		//Meshを読み込む
		std::string tmpStr1(reinterpret_cast<const char*>(modelFile.c_str()), modelFile.size());
		staticmesh.Load(tmpStr1, texDirectory);
		return staticmesh;
	}

	// マテリアル設定
	void SetMaterial(std::vector<std::shared_ptr<Material>>& materials, StaticMesh& staticmesh)
	{
		// マテリアル情報取得	
		std::vector<MATERIAL> mesh_materials = staticmesh.GetMaterials();

		// マテリアル数分ループ
		for (int i = 0; i < mesh_materials.size(); i++)
		{
			// マテリアルオブジェクト生成
			std::unique_ptr<Material> m = std::make_unique<Material>();

			// マテリアル情報をセット
			m->Create(mesh_materials[i]);

			// マテリアルオブジェクトを配列に追加
			materials.push_back(std::move(m));
		}
	}

	// 3D描画
	void DrawMesh3D(RenderContext* renderContext, MeshDrawData meshDrawData)
	{
		// 3D描画
		renderContext->cam->SetCamera(CameraType::_3D);

		Transform transform = meshDrawData.transform;

		// SRT情報作成
		Matrix r = Matrix::CreateFromYawPitchRoll(transform.rotation.y, transform.rotation.x, transform.rotation.z);
		Matrix t = Matrix::CreateTranslation(transform.position.x, transform.position.y, transform.position.z);
		Matrix s = Matrix::CreateScale(transform.scale.x, transform.scale.y, transform.scale.z);

		Matrix worldmtx;
		worldmtx = s * r * t;
		Renderer::SetWorldMatrix(&worldmtx); // GPUにセット

		renderContext->shader->SetGPU();

		// インデックスバッファ・頂点バッファをセット
		renderContext->meshRenderer->BeforeDraw();

		std::vector<SUBSET>& subsets = *meshDrawData.subsets;
		std::vector<std::shared_ptr<Material>>& materials = *meshDrawData.materials;
		std::vector<std::shared_ptr<Texture>>& textures = *meshDrawData.textures;

		//マテリアル数分ループ 
		for (int i = 0; i < subsets.size(); ++i)
		{
			// マテリアルをセット(サブセット情報の中にあるマテリアルインデックスを使用)
			materials[subsets[i].MaterialIdx]->SetGPU();

			if (materials[subsets[i].MaterialIdx]->isTextureEnable())
			{
				textures[subsets[i].MaterialIdx]->SetGPU();
			}

			renderContext->meshRenderer->DrawSubset(
				subsets[i].IndexNum,		// 描画するインデックス数
				subsets[i].IndexBase,		// 最初のインデックスバッファの位置	
				subsets[i].VertexBase);		// 頂点バッファの最初から使用
		}
	}
}