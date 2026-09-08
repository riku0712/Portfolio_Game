#include "TestObject2.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"

void TestObject2::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_BoundingBox>();

	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.position.x = 10.0f;
}

void TestObject2::UniqueUpdate()
{
	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.scale.x += 0.01f;
	transform.position.x -= 0.1f;
	transform.rotation.y += 0.1f;

	//std::cout << transform.position.x << std::endl;
}

void TestObject2::UniqueLateUpdate()
{

}

void TestObject2::UniqueNonStopUpdate()
{

}

void TestObject2::UniqueUninit()
{

}