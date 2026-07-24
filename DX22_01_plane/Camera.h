#pragma once
#include <SimpleMath.h>
#include "C_Transform.h"

using DirectX::SimpleMath::Vector3;
using DirectX::SimpleMath::Matrix;

// カメラの種類
enum class CameraType : int
{
	_3D,
	_2D,
};

// Cameraクラス
// カメラの基底クラス
class Camera {
public:
	Camera();
	~Camera() = default;

	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void Uninit() = 0;

	void SetCamera(const CameraType camera = CameraType::_3D);

	// 位置取得
	DirectX::SimpleMath::Vector3 GetPosition() const { return m_Transform.position; }
	// 位置入力
	void SetPosition(DirectX::SimpleMath::Vector3 pos) { m_Transform.position = pos; }

	// 回転取得
	DirectX::SimpleMath::Vector3 GetRotation() const { return m_Transform.rotation; }
	// 回転入力
	void SetRotation(DirectX::SimpleMath::Vector3 rot) { m_Transform.rotation = rot; }

	// 大きさ取得
	DirectX::SimpleMath::Vector3 GetScale() const { return m_Transform.scale; }
	// 大きさ入力
	void SetScale(DirectX::SimpleMath::Vector3 sca) { m_Transform.scale = sca; }

protected:
	// トランスフォーム
	Transform m_Transform;

	Vector3	m_Target{};
	Matrix	m_ViewMatrix{};
};