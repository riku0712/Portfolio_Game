#pragma once
#include <SimpleMath.h>

struct Transform
{
	DirectX::SimpleMath::Vector3 pos{ 0.0f,0.0f,0.0f };	// À•W
	DirectX::SimpleMath::Vector3 rot{ 0.0f,0.0f,0.0f };	// ‰ñ“]
	DirectX::SimpleMath::Vector3 sca{ 1.0f,1.0f,1.0f };	// ‘å‚«‚³
};