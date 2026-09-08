#include "TestObject.h"
#include "C_Transform.h"
#include "C_Draw.h"
#include "C_BoundingBox.h"

void TestObject::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Draw>();
	AddComponent<C_BoundingBox>();

	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.position.x = -10.0f;
}

void TestObject::UniqueUpdate()
{
	C_Transform* p_transform = GetComponent<C_Transform>();
	Transform& transform = p_transform->GetTransform();

	transform.scale.x += 0.01f;
	transform.position.x += 0.1f;
	transform.rotation.y += 0.1f;

	//std::cout << transform.position.x << std::endl;

	C_BoundingBox* p_bounding_box = GetComponent<C_BoundingBox>();
	std::vector<ObjectID> ids = p_bounding_box->HitObjects();

	if (ids.size() != 0)
	{
		std::cout << "test" << std::endl;
	}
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