#pragma once
#include <SimpleMath.h>
#include "ComponentBase.h"

//
// カメラシステムコンポーネント
//

// オブジェクトにカメラを持たせるコンポーネント。

// 機能
// ・

// カメラの種類
enum class CameraType
{
	CAMERA_3D,
	CAMERA_2D,
};

// 前方宣言
class C_Transform;

class C_CameraSystem : public ComponentInputter<ComponentType::CAMERA_SYSTEM>
{
public:
	explicit C_CameraSystem(Object& owner) : ComponentInputter(owner) {}
	~C_CameraSystem() override {};

	void Init() override;				// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	void SetCamera(CameraType camera_type);

private:
	C_Transform* m_c_transform;	// トランスフォームコンポーネント

	DirectX::SimpleMath::Vector3 m_target;		// 視点
	DirectX::SimpleMath::Matrix m_view_matrix;	// ビュー変換後行列
};