//#pragma once
//#include "Object.h"
//#include "MeshRenderer.h"
//#include "ObjectContainer.h"
//#include "EnemyBreed.h"
//
//// 前方宣言
//class Material;
//class Texture;
//class EnemyAction;
//class HPControl;
//
//// Enemyクラス
//// エネミーを作る際の基底クラス
//class Enemy : public ObjectImpl<Enemy, ObjectType::ENEMY>
//{
//private:
//	std::unique_ptr<HPControl> m_HPControl;		// HP管理
//
//	// 描画の為の情報（メッシュに関わる情報）
//	MeshRenderer m_MeshRenderer; // 頂点バッファ・インデックスバッファ・インデックス数
//
//	// 描画の為の情報（見た目に関わる部分）
//	std::vector<std::shared_ptr<Material>> m_Materials;	// マテリアル
//	std::vector<SUBSET> m_Subsets;						// サブセット
//	std::vector<std::shared_ptr<Texture>> m_Textures;	// テクスチャ
//
//	const EnemyBreed m_EnemyBreed;	// エネミーの種類
//
//	std::vector<std::unique_ptr<EnemyAction>> m_EnemyAction;	// 行動
//	bool m_IsKnockback;		// ノックバック中かどうか
//	float m_KnockbackPower;	// ノックバック力
//	bool m_IsInvincibility;		// 無敵状態かどうか
//	double m_InvincibilityCnt;	// 無敵時間カウント
//
//	ObjectID m_playerID;
//
//public:
//	Enemy(EnemyBreed enemyBreed);
//	virtual ~Enemy();
//
//	void Init() override;				// 初期化
//	void Update() override;				// 更新
//	void Draw(Camera* cam) override;	// 描画
//	void Uninit() override;				// 終了
//
//	void SetPlayerID(ObjectID playerID) { m_playerID = playerID; }
//
//protected:
//	void SetAction(std::unique_ptr<EnemyAction> enemyAction);	// 行動設定
//	void ActionUpdate();						// 行動更新
//	bool IsHitPlayer();	// プレイヤーと衝突したかどうか
//
//	void StartInvincibility() { m_IsInvincibility = true; }	// 無敵状態開始
//	void Invincibility();									// 無敵状態処理
//
//	void StartKnockback();	// ノックバック開始
//	void Knockback();		// ノックバック
//
//	void Dead();			// 死亡
//};