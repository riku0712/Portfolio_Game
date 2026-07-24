//#pragma once
//#include "Object.h"
//#include "MeshRenderer.h"
//#include "PlayerStatus.h"
//
//// 前方宣言
//class Material;
//class Texture;
//
//// Playerクラス
//// プレイヤーの動作やステータスを管理する
//class Player : public ObjectImpl<Player, ObjectType::PLAYER>
//{
//private:
//	// 描画の為の情報（メッシュに関わる情報）
//	MeshRenderer m_MeshRenderer; // 頂点バッファ・インデックスバッファ・インデックス数
//
//	// 描画の為の情報（見た目に関わる部分）
//	std::vector<std::shared_ptr<Material>> m_Materials;	// マテリアル
//	std::vector<SUBSET> m_Subsets;						// サブセット
//	std::vector<std::shared_ptr<Texture>> m_Textures;	// テクスチャ
//
//	// プレイヤーのステータス
//	PlayerStatus m_PlayerStatus;
//
//	// チャージしているかどうか
//	bool m_IsCharging;
//	// チャージ速度を管理する変数
//	double m_ChargeCnt;
//	// チャージ量
//	float m_ChargStacks;
//	// ダッシュ中かどうか
//	bool m_IsDash;
//	// ダッシュ力
//	float m_DashPower;
//
//	// 移動速度係数
//	float m_SpeedFactor;
//
//	void GoForward();	// 前進
//	void Turning();		// 旋回
//	void Charge();		// チャージ
//
//public:
//	Player();
//	virtual ~Player() {}
//
//	void Init() override;				// 初期化
//	void Update() override;				// 更新
//	void Draw(Camera* cam) override;	// 描画
//	void Uninit() override;				// 終了
//
//	// チャージしているかどうか取得
//	bool GetIsCharging() const { return m_IsCharging; }
//};