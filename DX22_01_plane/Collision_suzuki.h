#pragma once
#include "C_Transform.h"
#include	<algorithm>

// 球
struct BoundingSphere {
	DirectX::SimpleMath::Vector3	center;
	float	radius;
};

// AABB
struct BoundingBoxAABB {
	DirectX::SimpleMath::Vector3 min;
	DirectX::SimpleMath::Vector3 max;
};

// OBB
struct BoundingBoxOBB : public BoundingBoxAABB {
	DirectX::SimpleMath::Vector3 center;
	DirectX::SimpleMath::Vector3 worldcenter;

	// 中心軸
	DirectX::SimpleMath::Vector3 axisX;
	DirectX::SimpleMath::Vector3 axisY;
	DirectX::SimpleMath::Vector3 axisZ;

	// 大きさ
	float	lengthx;
	float	lengthy;
	float	lengthz;
};

// 球同士の当たり判定
bool IsHit(BoundingSphere p1, BoundingSphere p2);

// AABB同士の当たり判定
bool IsHit(BoundingBoxAABB p1, BoundingBoxAABB p2);

// AABB同士の当たり判定
bool IsHit(const BoundingBoxOBB& obbA, const BoundingBoxOBB& obbB);

// AABBと球の当たり判定
bool IsHit(BoundingSphere sphere, BoundingBoxAABB aabb);

// OBBと球の当たり判定
bool IsHit(BoundingSphere sphere, BoundingBoxOBB obb);

// AABB作成
BoundingBoxAABB MakeAABB(DirectX::SimpleMath::Vector3 centerposition, float width, float height, float depth);

BoundingBoxOBB SetOBB(
	DirectX::SimpleMath::Vector3 rot,					// 姿勢（回転角度）
	DirectX::SimpleMath::Vector3 pos,					// 中心座標（ワールド）
	float width,					// 幅
	float height,					// 高さ
	float depth);					// 奥行き

// 全頂点を座標変換した後をAABB求める
BoundingBoxAABB calcAABB(
	const std::vector<DirectX::SimpleMath::Vector3>& vertices,
	Transform transform);

// AABBから8頂点を取得
std::vector<DirectX::SimpleMath::Vector3> GetCorners(const BoundingBoxAABB& box);

// 座標変換した後のAABBを求める
BoundingBoxAABB TransformAABB(
	const BoundingBoxAABB& inAABB,
	Transform transform);

// バウンディングスフィアを作成する add date 2025/06/28 by suzuki)
BoundingSphere calcBSphere(
	const std::vector<DirectX::SimpleMath::Vector3>& vertices,
	Transform transform);