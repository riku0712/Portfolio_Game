#pragma once
#include "Camera.h"

// NoopCameraƒNƒ‰ƒX
// ‰½‚à‚µ‚È‚¢ƒJƒƒ‰

class NoopCamera : public Camera
{
public:
	NoopCamera();
	~NoopCamera();

	void Init() override;
	void Update() override;
	void Uninit() override;
};