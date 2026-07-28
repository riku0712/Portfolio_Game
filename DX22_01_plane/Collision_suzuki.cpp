#define NOMINMAX
#include "Collision_suzuki.h"

// OBBの重なりを判定する
bool CompareLengthOBB(const BoundingBoxOBB& ObbA, const BoundingBoxOBB& ObbB, const DirectX::SimpleMath::Vector3& vecSeparate,
	const DirectX::SimpleMath::Vector3& vecDistance)
{
	float fDistance{};

	// 分離軸に対する中心座標を結んだベクトルの射影距離
	fDistance = vecDistance.Dot(vecSeparate);
	fDistance = fabsf(fDistance);

	// 分離軸上にOBB-Aを投射した影の長さ
	float fShadowA = 0;

	// 分離軸上にOBB-Bを投射した影の長さ
	float fShadowB = 0;

	// OBB-Aの影を算出
	float fShadowAx{};
	float fShadowAy{};
	float fShadowAz{};

	fShadowAx = vecSeparate.Dot(ObbA.axisX);
	fShadowAx = fabsf(fShadowAx * (ObbA.lengthx / 2.0f));

	fShadowAy = vecSeparate.Dot(ObbA.axisY);
	fShadowAy = fabsf(fShadowAy * (ObbA.lengthy / 2.0f));

	fShadowAz = vecSeparate.Dot(ObbA.axisZ);
	fShadowAz = fabsf(fShadowAz * (ObbA.lengthz / 2.0f));

	fShadowA = fShadowAx + fShadowAy + fShadowAz;

	// OBB-Bの影を算出
	float fShadowBx{};
	float fShadowBy{};
	float fShadowBz{};

	fShadowBx = vecSeparate.Dot(ObbB.axisX);
	fShadowBx = fabsf(fShadowBx * (ObbB.lengthx / 2.0f));

	fShadowBy = vecSeparate.Dot(ObbB.axisY);
	fShadowBy = fabsf(fShadowBy * (ObbB.lengthy / 2.0f));

	fShadowBz = vecSeparate.Dot(ObbB.axisZ);
	fShadowBz = fabsf(fShadowBz * (ObbB.lengthz / 2.0f));

	fShadowB = fShadowBx + fShadowBy + fShadowBz;

	if (fDistance > fShadowA + fShadowB)
	{
		return false;
	}

	return true;
}

// 線分に平行な与えられた幅の４角形の座標を求める
void CalcQuadOrientedLine(
	DirectX::SimpleMath::Vector3 startpos,
	DirectX::SimpleMath::Vector3 endpos,
	DirectX::SimpleMath::Vector3* v,
	float width)
{

	// 垂直なベクトルを求める	
	DirectX::SimpleMath::Vector3 zaxis(0, 0, 1);
	DirectX::SimpleMath::Vector3 line = endpos - startpos;

	DirectX::SimpleMath::Vector3 ans;
	ans = line.Cross(zaxis);					// 外積
	ans.Normalize();							// 正規化

	DirectX::SimpleMath::Vector3 startposplus = startpos + ans * width / 2.0f;
	DirectX::SimpleMath::Vector3 startposminus = startpos - ans * width / 2.0f;

	DirectX::SimpleMath::Vector3 endposplus = endpos + ans * width / 2.0f;
	DirectX::SimpleMath::Vector3 endposminus = endpos - ans * width / 2.0f;

	v[0] = startposplus;
	v[1] = endposplus;

	v[2] = startposminus;
	v[3] = endposminus;

}

// 線分に平行な与えられた幅の４角形の座標を求める
void CalcQuadOrientedLine(
	DirectX::SimpleMath::Vector3 startpos,
	DirectX::SimpleMath::Vector3 endpos,
	DirectX::SimpleMath::Vector3 up,
	DirectX::SimpleMath::Vector3* v,
	float width)
{

	// 垂直なベクトルを求める	
	DirectX::SimpleMath::Vector3 zaxis = up;
	DirectX::SimpleMath::Vector3 line = endpos - startpos;



	DirectX::SimpleMath::Vector3 ans;
	ans = line.Cross(zaxis);					// 外積
	ans.Normalize();							// 正規化

	DirectX::SimpleMath::Vector3 startposplus = startpos + ans * width / 2.0f;
	DirectX::SimpleMath::Vector3 startposminus = startpos - ans * width / 2.0f;

	DirectX::SimpleMath::Vector3 endposplus = endpos + ans * width / 2.0f;
	DirectX::SimpleMath::Vector3 endposminus = endpos - ans * width / 2.0f;

	v[0] = startposplus;
	v[1] = endposplus;

	v[2] = startposminus;
	v[3] = endposminus;

}

// 球同士の当たり判定
bool IsHit(BoundingSphere p1, BoundingSphere p2)
{

	double length = (p1.center - p2.center).Length();

	double radiussum = p1.radius + p2.radius;

	return length <= radiussum;
}

// AABB同士の当たり判定
bool IsHit(BoundingBoxAABB p1, BoundingBoxAABB p2)
{

	// X座標
	if (p1.max.x < p2.min.x) {
		return false;
	}

	if (p1.min.x > p2.max.x) {
		return false;
	}

	// Y座標
	if (p1.max.y < p2.min.y) {
		return false;
	}

	if (p1.min.y > p2.max.y) {
		return false;
	}

	// Z座標
	if (p1.max.z < p2.min.z) {
		return false;
	}

	if (p1.min.z > p2.max.z) {
		return false;
	}

	return true;
}


// OBBの当たり判定を行う
bool IsHit(const BoundingBoxOBB& obbA, const BoundingBoxOBB& obbB) {

	// 分離軸
	DirectX::SimpleMath::Vector3 vecSeparate;

	// 2つのオブジェクトを結んだベクトルを計算
	DirectX::SimpleMath::Vector3 vecDistance;
	vecDistance = obbB.worldcenter - obbA.worldcenter;

	bool sts;

	const DirectX::SimpleMath::Vector3* OBB_A_Axis[3] = {
		&obbA.axisX,
		&obbA.axisY,
		&obbA.axisZ
	};

	const DirectX::SimpleMath::Vector3* OBB_B_Axis[3] = {
		&obbB.axisX,
		&obbB.axisY,
		&obbB.axisZ
	};

	// OBB-Aの3軸を分離軸にしてチェック
	for (int i = 0; i < 3; ++i)
	{
		vecSeparate = *OBB_A_Axis[i];
		sts = CompareLengthOBB(
			obbA,
			obbB,
			vecSeparate,
			vecDistance
		);
		if (sts == false)
		{
			return false;
		}
	}

	// OBB-Bの3軸を分離軸にしてチェック
	for (int i = 0; i < 3; ++i)
	{
		vecSeparate = *OBB_B_Axis[i];
		sts = CompareLengthOBB(
			obbA,
			obbB,
			vecSeparate,
			vecDistance
		);
		if (sts == false)
		{
			return false;
		}
	}

	// 外積を分離軸として計算
	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			DirectX::SimpleMath::Vector3 obbA_axis = *OBB_A_Axis[i];
			DirectX::SimpleMath::Vector3 obbB_axis = *OBB_B_Axis[j];

			DirectX::SimpleMath::Vector3 crossseparate;	// 外積ベクトル
			crossseparate = obbA_axis.Cross(obbB_axis);

			sts = CompareLengthOBB(
				obbA,
				obbB,
				crossseparate,
				vecDistance
			);
			if (sts == false)
			{
				return false;
			}
		}
	}

	return true;
}

BoundingBoxAABB MakeAABB(DirectX::SimpleMath::Vector3 centerposition, float width, float height, float depth) {

	BoundingBoxAABB aabb{};

	width = fabs(width);
	height = fabs(height);
	depth = fabs(depth);

	aabb.min.x = centerposition.x - width / 2.0f;
	aabb.min.y = centerposition.y - height / 2.0f;
	aabb.min.z = centerposition.z - depth / 2.0f;

	aabb.max.x = centerposition.x + width / 2.0f;
	aabb.max.y = centerposition.y + height / 2.0f;
	aabb.max.z = centerposition.z + depth / 2.0f;

	return aabb;
}

// AABBと点のもっと近い点を求める
void ClosestPtPointAABB(DirectX::SimpleMath::Vector3 p, BoundingBoxAABB aabb, DirectX::SimpleMath::Vector3& q)
{
	q.x = std::max(aabb.min.x,
		(p.x, aabb.max.x));
	q.y = std::max(aabb.min.y, std::min(p.y, aabb.max.y));
	q.z = std::max(aabb.min.z, std::min(p.z, aabb.max.z));
}

// AABBと点の距離を求める（２乗）
float SqDistPointAABB(DirectX::SimpleMath::Vector3 p, BoundingBoxAABB aabb)
{
	float sqDist = 0.0f;

	if (p.x < aabb.min.x) sqDist += (aabb.min.x - p.x) * (aabb.min.x - p.x);
	if (p.x > aabb.max.x) sqDist += (p.x - aabb.max.x) * (p.x - aabb.max.x);

	if (p.y < aabb.min.y) sqDist += (aabb.min.y - p.y) * (aabb.min.y - p.y);
	if (p.y > aabb.max.y) sqDist += (p.y - aabb.max.y) * (p.y - aabb.max.y);

	if (p.z < aabb.min.z) sqDist += (aabb.min.z - p.z) * (aabb.min.z - p.z);
	if (p.z > aabb.max.z) sqDist += (p.z - aabb.max.z) * (p.z - aabb.max.z);

	return sqDist;
}

// AABBと球の当たり判定
bool IsHit(BoundingSphere sphere, BoundingBoxAABB aabb)
{
	// AABBと点の距離を求める
	float lng = SqDistPointAABB(sphere.center, aabb);

	if (lng < sphere.radius * sphere.radius)
	{
		return true;
	}

	return false;
}

// OBBと球の当たり判定
bool IsHit(BoundingSphere sphere, BoundingBoxOBB obb)
{
	// OBBと点の距離を求める
	float lng = DistPointOBB(sphere.center, obb);

	if (lng < sphere.radius)
	{
		return true;
	}

	return false;
}

// OBBと点のもっと近い点を求める
void ClosestPtPointOBB(DirectX::SimpleMath::Vector3 point, BoundingBoxOBB obb, DirectX::SimpleMath::Vector3& answer)
{
	// 点からOBBの中心へのベクトル(差分を求めた)
	DirectX::SimpleMath::Vector3 diff = point - obb.worldcenter;

	answer = obb.worldcenter;

	// OBBのローカル座標に変換（軸は正規化されていることを前提とする）
	float obbaxisx = diff.Dot(obb.axisX);
	float obbaxisy = diff.Dot(obb.axisY);
	float obbaxisz = diff.Dot(obb.axisZ);

	// OBBの各軸に沿った最近接点を求める
	obbaxisx = std::clamp(obbaxisx, -0.5f * obb.lengthx, 0.5f * obb.lengthx);
	obbaxisy = std::clamp(obbaxisy, -0.5f * obb.lengthy, 0.5f * obb.lengthy);
	obbaxisz = std::clamp(obbaxisz, -0.5f * obb.lengthz, 0.5f * obb.lengthz);

	// ワールド座標に変換
	answer = obb.worldcenter + obb.axisX * obbaxisx + obb.axisY * obbaxisy + obb.axisZ * obbaxisz;
}

// OBBと点の距離を求める
float DistPointOBB(DirectX::SimpleMath::Vector3 point, BoundingBoxOBB obb)
{
	DirectX::SimpleMath::Vector3 answer{};

	// OBBと点のもっと近い点を求める
	ClosestPtPointOBB(point, obb, answer);
	// 距離を求める
	float length = (answer - point).Length();

	return length;
}

// OBBの設定
BoundingBoxOBB SetOBB(
	DirectX::SimpleMath::Vector3 rot,					// 姿勢（回転角度）
	DirectX::SimpleMath::Vector3 pos,					// 中心座標（ワールド）
	float width,					// 幅
	float height,					// 高さ
	float depth)					// 奥行
{
	BoundingBoxOBB obb{};

	BoundingBoxAABB aabb = MakeAABB(pos, width, height, depth);
	obb.max = aabb.max;
	obb.min = aabb.min;

	DirectX::SimpleMath::Matrix mtx = DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(rot.y, rot.x, rot.z);

	obb.axisX = DirectX::SimpleMath::Vector3(mtx._11, mtx._12, mtx._13);
	obb.axisY = DirectX::SimpleMath::Vector3(mtx._21, mtx._22, mtx._23);
	obb.axisZ = DirectX::SimpleMath::Vector3(mtx._31, mtx._32, mtx._33);

	obb.lengthx = width;
	obb.lengthy = height;
	obb.lengthz = depth;

	obb.worldcenter = pos;
	obb.center = DirectX::SimpleMath::Vector3(0, 0, 0);

	return obb;
}

// 座標変換した後のBSphereを全頂点から求める
BoundingSphere calcBSphere(const std::vector<DirectX::SimpleMath::Vector3>& vertices, const Transform transform)
{
	// 頂点がない場合のフェイルセーフ
	if (vertices.empty()) {
		return BoundingSphere{ DirectX::SimpleMath::Vector3(0,0,0), 0.0f };
	}

	DirectX::SimpleMath::Matrix mtx = transform.GetMatrix();

	// バグ修正: reserveを使ってメモリ確保のみ行う
	std::vector<DirectX::SimpleMath::Vector3> transformedVertices;
	transformedVertices.reserve(vertices.size());

	// 初期値を極端な値にしておく
	DirectX::SimpleMath::Vector3 minVec = { FLT_MAX, FLT_MAX, FLT_MAX };
	DirectX::SimpleMath::Vector3 maxVec = { -FLT_MAX, -FLT_MAX, -FLT_MAX };

	// 改善点1: 座標変換とAABBの最小/最大値の計算を1つのループに統合
	for (const auto& v : vertices) {
		DirectX::SimpleMath::Vector3 tv = DirectX::SimpleMath::Vector3::Transform(v, mtx);
		transformedVertices.push_back(tv);

		minVec.x = std::min(minVec.x, tv.x);
		minVec.y = std::min(minVec.y, tv.y);
		minVec.z = std::min(minVec.z, tv.z);

		maxVec.x = std::max(maxVec.x, tv.x);
		maxVec.y = std::max(maxVec.y, tv.y);
		maxVec.z = std::max(maxVec.z, tv.z);
	}

	DirectX::SimpleMath::Vector3 center = (minVec + maxVec) / 2.0f;

	// 改善点2: ループ内での重い平方根(sqrt)計算を避けるため、二乗距離で比較する
	float maxRadiusSq = 0.0f;
	for (const auto& tv : transformedVertices) {
		// DirectX::SimpleMath::Vector3に LengthSquared() (二乗距離) があればそれを使うのがベストです
		// 無ければ以下のように計算します
		float dx = tv.x - center.x;
		float dy = tv.y - center.y;
		float dz = tv.z - center.z;
		float distSq = (dx * dx) + (dy * dy) + (dz * dz);

		if (distSq > maxRadiusSq) {
			maxRadiusSq = distSq;
		}
	}

	BoundingSphere bs;
	bs.center = center;
	// 最後に1回だけ平方根を計算する
	bs.radius = std::sqrt(maxRadiusSq);

	return bs;
}

// 座標変換した後のAABBを全頂点から求める
BoundingBoxAABB calcAABB(const std::vector<DirectX::SimpleMath::Vector3>& vertices, Transform transform)
{

	DirectX::SimpleMath::Matrix mtx =
		DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(transform.rotation.y, transform.rotation.x, transform.rotation.z);

	std::vector<DirectX::SimpleMath::Vector3> transformedVertices(vertices.size());

	// 座標変換
	for (const auto& v : vertices) {
		transformedVertices.push_back(DirectX::SimpleMath::Vector3::Transform(v, mtx));
	}

	// AABBの最小値と最大値を求める
	BoundingBoxAABB aabb{};

	DirectX::SimpleMath::Vector3 minVec = transformedVertices.front();
	DirectX::SimpleMath::Vector3 maxVec = transformedVertices.front();

	for (const auto& v : transformedVertices) {
		minVec.x = std::min(minVec.x, v.x);
		minVec.y = std::min(minVec.y, v.y);
		minVec.z = std::min(minVec.z, v.z);

		maxVec.x = std::max(maxVec.x, v.x);
		maxVec.y = std::max(maxVec.y, v.y);
		maxVec.z = std::max(maxVec.z, v.z);
	}

	aabb.min.x = minVec.x;
	aabb.min.y = minVec.y;
	aabb.min.z = minVec.z;
	aabb.max.x = maxVec.x;
	aabb.max.y = maxVec.y;
	aabb.max.z = maxVec.z;

	return aabb;
}


// AABBから8頂点を取得
std::vector<DirectX::SimpleMath::Vector3> GetCorners(const BoundingBoxAABB& box) {
	const auto& min = box.min;
	const auto& max = box.max;

	return {
		DirectX::SimpleMath::Vector3(min.x, min.y, min.z),
		DirectX::SimpleMath::Vector3(max.x, min.y, min.z),
		DirectX::SimpleMath::Vector3(min.x, max.y, min.z),
		DirectX::SimpleMath::Vector3(max.x, max.y, min.z),
		DirectX::SimpleMath::Vector3(min.x, min.y, max.z),
		DirectX::SimpleMath::Vector3(max.x, min.y, max.z),
		DirectX::SimpleMath::Vector3(min.x, max.y, max.z),
		DirectX::SimpleMath::Vector3(max.x, max.y, max.z)
	};
}

// 座標変換した後のAABBを求める
BoundingBoxAABB TransformAABB(const BoundingBoxAABB& inAABB, Transform transform)
{

	std::vector<DirectX::SimpleMath::Vector3> corners = GetCorners(inAABB);	// AABBの8頂点を取得

	// SRT情報から行列を取得	
	DirectX::SimpleMath::Matrix mtx = transform.GetMatrix();

	std::vector<DirectX::SimpleMath::Vector3> transformedVertices{};

	// 座標変換
	for (const auto& v : corners) {
		transformedVertices.push_back(DirectX::SimpleMath::Vector3::Transform(v, mtx));
	}

	// AABBの最小値と最大値を求める
	BoundingBoxAABB aabb{};

	DirectX::SimpleMath::Vector3 minVec = transformedVertices.front();
	DirectX::SimpleMath::Vector3 maxVec = transformedVertices.front();

	for (const auto& v : transformedVertices) {
		minVec.x = std::min(minVec.x, v.x);
		minVec.y = std::min(minVec.y, v.y);
		minVec.z = std::min(minVec.z, v.z);

		maxVec.x = std::max(maxVec.x, v.x);
		maxVec.y = std::max(maxVec.y, v.y);
		maxVec.z = std::max(maxVec.z, v.z);
	}

	aabb.min.x = minVec.x;
	aabb.min.y = minVec.y;
	aabb.min.z = minVec.z;
	aabb.max.x = maxVec.x;
	aabb.max.y = maxVec.y;
	aabb.max.z = maxVec.z;

	return aabb;
}