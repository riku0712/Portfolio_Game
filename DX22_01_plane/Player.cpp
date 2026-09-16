#include "Player.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"
#include "C_HealthSystem.h"
#include "C_PlayerMovement.h"
#include "C_Tracking.h"

void Player::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_BoundingBox>();
	AddComponent<C_PlayerMovement>();
}

void Player::UniqueUpdate()
{
	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform transform = p_transform->GetTransform();
}

void Player::UniqueLateUpdate()
{

}

void Player::UniqueNonStopUpdate()
{

}

void Player::UniqueUninit()
{

}