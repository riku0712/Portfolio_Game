#pragma once
#include "C_Transform.h"
#include <algorithm>

namespace Collision
{
	// 球
	struct BoundingSphere
	{
		DirectX::SimpleMath::Vector3 center;
		float radius;
	};

	// AABB
	struct BoundingBoxAABB
	{
		DirectX::SimpleMath::Vector3 min;
		DirectX::SimpleMath::Vector3 max;
	};

	// OBB
	struct BoundingBoxOBB : public BoundingBoxAABB
	{
		DirectX::SimpleMath::Vector3 center;
		DirectX::SimpleMath::Vector3 worldcenter;

		// 中心軸
		DirectX::SimpleMath::Vector3 axisX;
		DirectX::SimpleMath::Vector3 axisY;
		DirectX::SimpleMath::Vector3 axisZ;

		// 大きさ
		float lengthx;
		float lengthy;
		float lengthz;
	};

	// 球同士の当たり判定
	bool IsHit(BoundingSphere p1, BoundingSphere p2);

	// AABB同士の当たり判定
	bool IsHit(BoundingBoxAABB p1, BoundingBoxAABB p2);

	// OBB同士の当たり判定
	bool IsHit(const BoundingBoxOBB& obbA, const BoundingBoxOBB& obbB);

	// AABBと球の当たり判定
	bool IsHit(BoundingSphere sphere, BoundingBoxAABB aabb);

	// OBBと球の当たり判定
	bool IsHit(BoundingSphere sphere, BoundingBoxOBB obb);

	// AABB作成
	BoundingBoxAABB MakeAABB(DirectX::SimpleMath::Vector3 centerposition, float width, float height, float depth);

	// OBB作成
	BoundingBoxOBB MakeOBB(DirectX::SimpleMath::Vector3 rot, DirectX::SimpleMath::Vector3 pos, float width, float height, float depth);

	// 球作成
	BoundingSphere MakeSphere(DirectX::SimpleMath::Vector3 centerposition, float radius);
}