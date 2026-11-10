#pragma once
/*
#include "Enemy.h"

// zombieクラス
// ゾンビの動作やステータスを管理する
class Zombie : public Enemy
{
private:
	// 描画の為の情報（メッシュに関わる情報）
	MeshRenderer m_MeshRenderer; // 頂点バッファ・インデックスバッファ・インデックス数

	// 描画の為の情報（見た目に関わる部分）
	std::vector<std::shared_ptr<Material>> m_Materials;	// マテリアル
	std::vector<SUBSET> m_Subsets;						// サブセット
	std::vector<std::shared_ptr<Texture>> m_Textures;	// テクスチャ

public:
	Zombie() = default; // デフォルトコンストラクタ
	Zombie(Transform transform);

	void Init() override;				// 初期化
	void Update() override;				// 更新
	void Draw(Camera* cam) override;	// 描画
	void Uninit() override;				// 終了
};
*/