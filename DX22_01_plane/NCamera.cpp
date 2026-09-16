#include "NCamera.h"
#include "C_Transform.h"
#include "C_CameraSystem.h"

void NCamera::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_CameraSystem>();

}

void NCamera::UniqueUpdate()
{

}

void NCamera::UniqueLateUpdate()
{

}

void NCamera::UniqueNonStopUpdate()
{

}

void NCamera::UniqueUninit()
{

}