#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"

//
// トランスフォーム制御コンポーネント
//

// オブジェクトのトランスフォームを制御するコンポーネント。

// 機能
// ・座標、回転、大きさを保持する。
// ・トランスフォームのコピーを取得、設定を行える。

// トランスフォーム
struct Transform
{
	DirectX::SimpleMath::Vector3 position{ 0.0f,0.0f,0.0f };	// 座標
	DirectX::SimpleMath::Vector3 rotation{ 0.0f,0.0f,0.0f };	// 向き（度）
	DirectX::SimpleMath::Vector3 scale{ 1.0f,1.0f,1.0f };		// 大きさ

	DirectX::SimpleMath::Matrix GetMatrix() const 
	{
		// 移動
		DirectX::SimpleMath::Matrix position_mtx;
		position_mtx =
			DirectX::SimpleMath::Matrix::CreateTranslation(position.x, position.y, position.z);

		// 回転
		// 度からラジアンに変換
		float pitch = DirectX::XMConvertToRadians(rotation.x);
		float yaw = DirectX::XMConvertToRadians(rotation.y);
		float roll = DirectX::XMConvertToRadians(rotation.z);

		DirectX::SimpleMath::Matrix rotation_mtx;
		rotation_mtx =
			DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(yaw, pitch, roll);

		// 拡大縮小
		DirectX::SimpleMath::Matrix scale_mtx;
		scale_mtx =
			DirectX::SimpleMath::Matrix::CreateScale(scale.x, scale.y, scale.z);

		// 合成
		DirectX::SimpleMath::Matrix mtx = scale_mtx * rotation_mtx * position_mtx;

		return mtx;
	}

	// 度からラジアンに変換
	DirectX::SimpleMath::Vector3 GetRadians() const
	{
		float pitch = DirectX::XMConvertToRadians(rotation.x);
		float yaw = DirectX::XMConvertToRadians(rotation.y);
		float roll = DirectX::XMConvertToRadians(rotation.z);

		DirectX::SimpleMath::Vector3 radian = { pitch, yaw, roll };

		return radian;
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

	// トランスフォームを取得
	DirectX::SimpleMath::Vector3 GetPosition() const { return m_transform.position; }
	DirectX::SimpleMath::Vector3 GetRotation() const { return m_transform.rotation; }
	DirectX::SimpleMath::Vector3 GetScale() const { return m_transform.scale; }
	DirectX::SimpleMath::Matrix GetMatrix() const { return m_transform.GetMatrix(); }

	// トランスフォームを設定
	void SetTransform(Transform transform) { m_transform = transform; }
	void SetPosition(DirectX::SimpleMath::Vector3 positon) { m_transform.position = positon; }
	void SetRotation(DirectX::SimpleMath::Vector3 rotation) { m_transform.rotation = rotation; }
	void SetScale(DirectX::SimpleMath::Vector3 scale) { m_transform.scale = scale; }

private:
	Transform m_transform {};	// トランスフォーム
};