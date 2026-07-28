#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"

//
// トランスフォーム制御コンポーネント
//

// オブジェクトのトランスフォームを制御するコンポーネント。

// 機能
// ・座標、回転、大きさを保持する。
// ・トランスフォームの参照を提供する。

// トランスフォーム
struct Transform
{
	DirectX::SimpleMath::Vector3 position{ 0.0f,0.0f,0.0f };	// 座標
	DirectX::SimpleMath::Vector3 rotation{ 0.0f,0.0f,0.0f };	// 回転
	DirectX::SimpleMath::Vector3 scale{ 1.0f,1.0f,1.0f };		// 大きさ

	DirectX::SimpleMath::Matrix GetMatrix() const {
		// 移動
		DirectX::SimpleMath::Matrix position_mtx;
		position_mtx =
			DirectX::SimpleMath::Matrix::CreateTranslation(position.x, position.y, position.z);

		// 回転
		DirectX::SimpleMath::Matrix rotation_mtx;
		rotation_mtx =
			DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(rotation.y, rotation.x, rotation.z);

		// 拡大縮小
		DirectX::SimpleMath::Matrix scale_mtx;
		scale_mtx =
			DirectX::SimpleMath::Matrix::CreateScale(scale.x, scale.y, scale.z);

		// 合成
		DirectX::SimpleMath::Matrix mtx = scale_mtx * rotation_mtx * position_mtx;

		return mtx;
	}
};

class C_Transform : public ComponentInputter<ComponentType::TRANSFORM>
{
public:
	explicit C_Transform(Object& owner) : ComponentInputter(owner) {}
	~C_Transform() override = default;

	void Init() override {};			// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	Transform& GetTransform() { return m_transform; }	// トランスフォーム取得

private:
	Transform m_transform{};	// トランスフォーム
};