#include "TestObject.h"
#include "C_Transform.h"

void TestObject::UniqueInit()
{
	AddComponent<C_Transform>();
}

void TestObject::UniqueUpdate()
{
	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.position.x += 1;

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