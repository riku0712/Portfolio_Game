#pragma once
#include <SimpleMath.h>
#include "Object.h"
#include "C_Transform.h"

// カメラの種類
enum class CameraType : int
{
	_3D,
	_2D,
};

class Camera : public ObjectInputter<ObjectType::CAMERA>
{
public:
	explicit Camera(ObjectID id) : ObjectInputter(id) {}
	~Camera() = default;

	// カメラの設定
	void SetCamera(CameraType camera);

protected:
	void UniqueInit() override;				// オブジェクトごとの初期化
	void UniqueUpdate() override;			// オブジェクトごとの更新
	void UniqueLateUpdate() override {};	// オブジェクトごとのUpdate完了後に更新
	void UniqueNonStopUpdate() override {};	// オブジェクトごとの時間停止を受けない更新
	void UniqueUninit() override;			// オブジェクトごとの終了

	DirectX::SimpleMath::Vector3 m_target;		// 注視点
	DirectX::SimpleMath::Matrix	m_viewMatrix;

private:

};