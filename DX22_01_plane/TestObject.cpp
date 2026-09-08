#include "TestObject.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"

void TestObject::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_BoundingBox>();
}

void TestObject::UniqueUpdate()
{
	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.position.x += 0.1f;
	transform.rotation.y += 0.1f;

	std::cout << transform.position.x << std::endl;
}

void TestObject::UniqueLateUpdate()
{

}

void TestObject::UniqueNonStopUpdate()
{

}

void TestObject::UniqueUninit()
{

}