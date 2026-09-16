//#include "TestObject2.h"
//#include "C_Transform.h"
//#include "C_Draw.h"
//#include "C_BoundingBox.h"
//#include "C_HealthSystem.h"
//
//void TestObject2::UniqueInit()
//{
//	AddComponent<C_Transform>();
//	AddComponent<C_Draw>();
//	AddComponent<C_BoundingBox>();
//	AddComponent<C_HealthSystem>();
//
//	C_Transform* p_transform = GetComponent<C_Transform>();
//	Transform& transform = p_transform->GetTransform();
//
//	transform.position.x = 10.0f;
//
//	C_HealthSystem* p_health_system = GetComponent<C_HealthSystem>();
//	p_health_system->SetHealth(100);
//}
//
//void TestObject2::UniqueUpdate()
//{
//	C_Transform* p_transform = GetComponent<C_Transform>();
//	Transform& transform = p_transform->GetTransform();
//
//	transform.scale.x += 0.01f;
//	transform.position.x -= 0.1f;
//	transform.rotation.y += 0.1f;
//
//	//std::cout << transform.position.x << std::endl;
//}
//
//void TestObject2::UniqueLateUpdate()
//{
//
//}
//
//void TestObject2::UniqueNonStopUpdate()
//{
//
//}
//
//void TestObject2::UniqueUninit()
//{
//
//}