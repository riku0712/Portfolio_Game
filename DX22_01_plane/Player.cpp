#include "Player.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"
#include "C_HealthSystem.h"
#include "C_PlayerMovement.h"

static float test;

void Player::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_BoundingBox>();
	AddComponent<C_HealthSystem>();
	AddComponent<C_PlayerMovement>();

	GetComponent<C_Transform>()->SetPosition({ 0.0f, 0.0f, -20.0f });
	GetComponent<C_Transform>()->SetRotation({ 0.0f, 180.0f, 0.0f });
}

void Player::UniqueUpdate()
{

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
