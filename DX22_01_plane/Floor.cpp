#include "Floor.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_UVScroll.h"

void Floor::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_UVScroll>();

	GetComponent<C_Transform>()->SetPosition({ 0.0f, 0.0f, 100.0f });
	GetComponent<C_Transform>()->SetRotation({ 90.0f, 0.0f, 0.0f });
	GetComponent<C_Transform>()->SetScale({ 300.0f, 300.0f, 1.0f });

	GetComponent<C_Draw>()->SetUVScale(60, 60);

	//GetComponent<C_UVScroll>()->SetYScrollSpeed(-0.1f);
	GetComponent<C_UVScroll>()->Start();
}

void Floor::UniqueUpdate()
{

}

void Floor::UniqueLateUpdate()
{

}

void Floor::UniqueNonStopUpdate()
{

}

void Floor::UniqueUninit()
{

}