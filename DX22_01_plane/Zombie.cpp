/*
#include "Zombie.h"
#include "Material.h"
#include "Texture.h"
#include "StaticMesh.h"
#include "DrawingSetting.h"
#include "HPControl.h"
#include "Game.h"
#include "sound.h"
#include "RenderAssetsManager.h"

#include "RandomWalk.h"

#include "debug//DebugManager.h"

Zombie::Zombie(Transform transform)
	: Enemy(transform)
{
}

// 初期化
void Zombie::Init()
{
	// HP設定
	m_HPControl = std::make_unique<HPControl>(1);

	// 当たり判定設定
	m_BoxCollision.max = { 1.0f, 2.0f, 1.0f };
	m_BoxCollision.min = { -1.0f, 0.0f, -1.0f };

	// 描画関係の初期化
	{
		const auto& assets = RenderAssetsManager::GetInstance().GetAssets(AssetsName::ZOMBIE);

		m_MeshRenderer = assets.meshRenderer;

		// シェーダオブジェクト生成
		m_Shader = assets.shader;

		// サブセット情報取得
		m_Subsets = assets.subsets;

		// テクスチャ情報取得
		m_Textures = assets.textures;

		// マテリアル設定
		m_Materials = assets.materials;
	}

	// 行動の初期化
	{
		// ランダム歩行
		auto randomWalk = std::make_unique<RandomWalk>(m_Transform);
		randomWalk->SetSpeed(7.5f);
		SetAction(std::move(randomWalk));
	}
}

// 更新
void Zombie::Update()
{
	// プレイヤーと衝突したかどうか
	if (IsHitPlayer())
	{
		Game::GetInstance().GetSound()->Play(HIT_SOUND);
		// 衝突していたらダメージを受ける
		m_HPControl->Damage();
		// 無敵状態開始
		StartInvincibility();
		// ノックバック開始
		StartKnockback();
	}

	// 無敵状態処理
	Invincibility();
	// ノックバック処理
	Knockback();

	// 死亡したかどうかの判定
	if (m_HPControl->IsDead())
	{
		Game::GetInstance().GetSound()->Play(DEAD_SOUND);
		// 死亡
		Dead();
		// 行動を更新せずに終了
		return;
	}

	// 行動更新
	ActionUpdate();
}

// 描画
void Zombie::Draw(Camera* cam)
{
	drawingSetting::RenderContext renderContext = { cam, &m_Shader,&m_MeshRenderer };
	drawingSetting::MeshDrawData meshDrawData = { m_Transform, &m_Subsets, &m_Materials, &m_Textures };

	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
}

// 終了
void Zombie::Uninit()
{

}
*/