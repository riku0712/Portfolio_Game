//#include "TestObject.h"
//#include "C_Transform.h"
//#include "C_Draw.h"
//#include "C_BoundingBox.h"
//#include "C_HealthSystem.h"
//#include "TestObject2.h"
//
//void TestObject::UniqueInit()
//{
//	AddComponent<C_Transform>();
//	AddComponent<C_Draw>();
//	AddComponent<C_BoundingBox>();
//	AddComponent<C_HealthSystem>();
//
//	C_Transform* p_transform = GetComponent<C_Transform>();
//	Transform& transform = p_transform->GetTransform();
//
//	transform.position.x = -10.0f;
//
//	C_HealthSystem* p_health_system = GetComponent<C_HealthSystem>();
//	p_health_system->SetHealth(100);
//}
//
//void TestObject::UniqueUpdate()
//{
//	C_Transform* p_transform = GetComponent<C_Transform>();
//	Transform& transform = p_transform->GetTransform();
//
//	transform.scale.x += 0.01f;
//	transform.position.x += 0.1f;
//	transform.rotation.y += 0.1f;
//
//	//std::cout << transform.position.x << std::endl;
//
//	C_BoundingBox* p_bounding_box = GetComponent<C_BoundingBox>();
//	std::vector<ObjectID> ids = p_bounding_box->HitObjects();
//
//	C_HealthSystem* p_health_system = GetComponent<C_HealthSystem>();
//
//	if (ids.size() != 0)
//	{
//		for (int i = 0; i < ids.size(); ++i)
//		{
//			TestObject2* test2 = ObjectContainer::GetInstance().GetObjectByID<TestObject2>(ids[i]);
//			std::cout << test2->GetID().index << "," << test2->GetID().generation << std::endl;
//
//			p_health_system->Damage(10);
//			std::cout << "HP:" << p_health_system->GetNowHealth() << std::endl;
//
//			if (p_health_system->IsDead())
//			{
//				std::cout << "dead" << std::endl;
//			}
//		}
//		std::cout << std::endl;
//	}
//}
//
//void TestObject::UniqueLateUpdate()
//{
//
//}
//
//void TestObject::UniqueNonStopUpdate()
//{
//
//}
//
//void TestObject::UniqueUninit()
//{
//
//}