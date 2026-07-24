#include "Renderer.h"
#include "Camera.h"
#include "Window.h"
#include "input.h"
#include "Game.h"
#include "TimeManager.h"

#include "Player.h"
#include "Material.h"
#include "Texture.h"

#include "debug//DebugManager.h"
#include "ObjectManager.h"

Camera::Camera()
	:m_Transform(Vector3{ 0.0f, 10.0f, -60.0f }, Vector3{ 0.0f, 0.0f, 0.0f }, Vector3{ 1.0f, 1.0f, 1.0f })
	,m_Target()
	,m_ViewMatrix()
{
}

// 描画処理
void Camera::SetCamera(const CameraType cameraType)
{
	switch (cameraType)
	{
	case CameraType::_3D:
	{
		// 前後
		float pitch = DirectX::XMConvertToRadians(m_Transform.rotation.x);
		// 左右
		float yaw = DirectX::XMConvertToRadians(m_Transform.rotation.y);
		// 傾き
		float roll = DirectX::XMConvertToRadians(m_Transform.rotation.z);

		Matrix rotationMatrix = Matrix::CreateFromYawPitchRoll(yaw, pitch, roll);

		// ビュー変換後列作成
		Vector3 up = Vector3::Transform(Vector3(0, 1, 0), rotationMatrix);
		m_ViewMatrix = DirectX::XMMatrixLookAtLH(m_Transform.position, m_Target, up);	// 左手系

		Renderer::SetViewMatrix(&m_ViewMatrix);

		// プロジェクション行列の生成
		constexpr float fieldOfView = DirectX::XMConvertToRadians(45.0f);    // 視野角

		float aspectRatio = static_cast<float>(Window::GetInstance().GetWidth()) / static_cast<float>(Window::GetInstance().GetHeight());	// アスペクト比	
		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ

		// プロジェクション行列の生成
		Matrix projectionMatrix;
		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, aspectRatio, nearPlane, farPlane);	//左手系

		Renderer::SetProjectionMatrix(&projectionMatrix);
		break;
	}
	case CameraType::_2D:
	{
		// ビュー変換後列作成
		Vector3 pos = { 0.0f, 0.0f, -10.0f };
		Vector3 tgt = { 0.0f, 0.0f, 1.0f };
		Vector3 up = Vector3(0.0f, 1.0f, 0.0f);
		m_ViewMatrix = DirectX::XMMatrixLookAtLH(pos, tgt, up);	// 左手系
		Renderer::SetViewMatrix(&m_ViewMatrix);

		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ
		// プロジェクション行列の生成
		Matrix projectionMatrix;
		projectionMatrix = DirectX::XMMatrixOrthographicLH(static_cast<float>(Window::GetInstance().GetWidth()), static_cast<float>(Window::GetInstance().GetHeight()), nearPlane, farPlane);
		projectionMatrix = DirectX::XMMatrixTranspose(projectionMatrix);
		Renderer::SetProjectionMatrix(&projectionMatrix);
		break;
	}
	default:
		break;
	}
}