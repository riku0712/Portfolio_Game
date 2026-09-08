#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Texture.h"
#include "Mesh.h"
#include "renderer.h"

//
// スタティックメッシュクラス
//

// スタティックメッシュを作成するためのクラス。

// 機能
// ・Assimpを使用して静的3Dモデルを読み込む。
// ・モデルのインデックスデータを管理する。
// ・モデルのマテリアル情報を管理する。
// ・モデルのサブセット情報を管理する。
// ・モデルに使用されているテクスチャ情報を管理する。

class StaticMesh : public Mesh {
public:
	void Load(std::string filename, std::string texturedirectory="");

	const std::vector<MATERIAL>& GetMaterials() { return m_materials; }
	const std::vector<SUBSET>& GetSubsets() { return m_subsets; }
	const std::vector<std::string>& GetTextureNames() { return m_texturenames; }
	std::vector<std::shared_ptr<Texture>> GetTextures() { return std::move(m_textures); }

private:
	std::vector<MATERIAL> m_materials;					// マテリアル情報
	std::vector<std::string> m_texturenames;			// テクスチャ名
	std::vector<SUBSET> m_subsets;						// サブセット情報
	std::vector<std::shared_ptr<Texture>>	m_textures;	// テクスチャ群

};