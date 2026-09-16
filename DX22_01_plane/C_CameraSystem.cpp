#include "C_CameraSystem.h"
#include "C_Transform.h"
#include "Object.h"
#include "Renderer.h"
#include "Window.h"

// 初期化
void C_CameraSystem::Init()
{
	// 所有者のトランスフォームコンポーネントを取得
	m_c_transform = GetOwner().GetComponent<C_Transform>();
	assert(m_c_transform != nullptr);
}

void C_CameraSystem::SetCamera(CameraType camera_type)
{
	switch (camera_type)
	{
	case CameraType::CAMERA_3D:
	{
		Transform transform = m_c_transform->GetTransform();

		// 前後
		float pitch = DirectX::XMConvertToRadians(transform.rotation.x);
		// 左右
		float yaw = DirectX::XMConvertToRadians(transform.rotation.y);
		// 傾き
		float roll = DirectX::XMConvertToRadians(transform.rotation.z);

		DirectX::SimpleMath::Matrix rotationMatrix = 
			DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(yaw, pitch, roll);

		// ビュー変換後列作成
		DirectX::SimpleMath::Vector3 up = 
			DirectX::SimpleMath::Vector3::Transform({ 0.0f, 1.0f, 0.0f }, rotationMatrix);
		m_view_matrix = DirectX::XMMatrixLookAtLH(transform.position, m_target, up);	// 左手系

		Renderer::SetViewMatrix(&m_view_matrix);

		// プロジェクション行列の生成
		constexpr float fieldOfView = DirectX::XMConvertToRadians(45.0f);    // 視野角

		float aspectRatio = 
			static_cast<float>(Window::GetInstance().GetWidth()) / static_cast<float>(Window::GetInstance().GetHeight());	// アスペクト比	
		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ

		// プロジェクション行列の生成
		DirectX::SimpleMath::Matrix projectionMatrix;
		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, aspectRatio, nearPlane, farPlane);	//左手系

		Renderer::SetProjectionMatrix(&projectionMatrix);
		break;
	}
	case CameraType::CAMERA_2D:
	{
		// ビュー変換後列作成
		DirectX::SimpleMath::Vector3 pos = { 0.0f, 0.0f, -10.0f };
		DirectX::SimpleMath::Vector3 tgt = { 0.0f, 0.0f, 1.0f };
		DirectX::SimpleMath::Vector3 up = { 0.0f, 1.0f, 0.0f };
		m_view_matrix = DirectX::XMMatrixLookAtLH(pos, tgt, up);	// 左手系
		Renderer::SetViewMatrix(&m_view_matrix);

		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ
		// プロジェクション行列の生成
		DirectX::SimpleMath::Matrix projection_matrix;
		projection_matrix = DirectX::XMMatrixOrthographicLH(static_cast<float>(Window::GetInstance().GetWidth()), static_cast<float>(Window::GetInstance().GetHeight()), nearPlane, farPlane);
		projection_matrix = DirectX::XMMatrixTranspose(projection_matrix);
		Renderer::SetProjectionMatrix(&projection_matrix);
		break;
	}
	default:
		break;
	}
}