#pragma once
#include	"transform.h"
#include	<algorithm>

/**
 * @struct SRT
 * @brief スケール、回転、平行移動（Translation）情報を格納する構造体
 */
struct SRT {
	DirectX::SimpleMath::Vector3 scale = { 1.0f,1.0f,1.0f };  ///< スケール情報
	DirectX::SimpleMath::Vector3 rot = { 0.0f,0.0f,0.0f };    ///< 回転情報
	DirectX::SimpleMath::Vector3 pos = { 0.0f,0.0f,0.0f };    ///< 平行移動（位置）情報
	DirectX::SimpleMath::Vector3 pivot = { 0.0f,0.0f,0.0f };	 ///< 回転PIVOT情報


	DirectX::SimpleMath::Matrix GetMatrix() const {
		// 平行移動
		DirectX::SimpleMath::Matrix tmtx;
		tmtx = DirectX::SimpleMath::Matrix::CreateTranslation(pos.x, pos.y, pos.z);

		// 回転
		DirectX::SimpleMath::Matrix rmtx;
		rmtx = DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(rot.y, rot.x, rot.z);

		// ピボット処理
		DirectX::SimpleMath::Matrix pivotmtx1;
		DirectX::SimpleMath::Matrix pivotmtx2;
		pivotmtx1 = DirectX::SimpleMath::Matrix::CreateTranslation(-pivot.x, -pivot.y, -pivot.z);
		pivotmtx2 = DirectX::SimpleMath::Matrix::CreateTranslation(pivot.x, pivot.y, pivot.z);

		// 拡大縮小
		DirectX::SimpleMath::Matrix smtx;
		smtx = DirectX::SimpleMath::Matrix::CreateScale(scale.x, scale.y, scale.z);

		// 合成
		DirectX::SimpleMath::Matrix mtx = smtx * pivotmtx1 * rmtx * pivotmtx2 * tmtx;

		return mtx;
	}
};

/**
 * @struct SRTQ
 * @brief スケール、回転、平行移動（Translation）情報を格納する構造体の拡張（QUATERNION追加）
 */
struct SRTQ :public SRT {
	DirectX::SimpleMath::Quaternion	quat = { 0.0f,0.0f,0.0f,1.0f };

	SRTQ() {
		scale = DirectX::SimpleMath::Vector3(1, 1, 1);		// scale
		pos = DirectX::SimpleMath::Vector3(0, 0, 0);			// pos
		rot = DirectX::SimpleMath::Vector3(0, 0, 0);			// rot
		quat = DirectX::SimpleMath::Quaternion(0, 0, 0, 1);	// quat
	};
};



namespace GM31 {
	namespace GE {
		namespace {}
		namespace Collision {
			// 円柱定義
			struct BoundingCylinder {
				DirectX::SimpleMath::Vector3    bottom;						// 底
				DirectX::SimpleMath::Vector3    top;							// 上
				float      radius;						// 半径
			};

			// 球定義
			struct BoundingSphere {
				DirectX::SimpleMath::Vector3	center;
				float	radius;
			};

			// セグメント（線分）
			struct Segment {
				DirectX::SimpleMath::Vector3		startpoint;				// 開始点
				DirectX::SimpleMath::Vector3		endpoint;				// 終了点
			};

			// 直線
			struct Line {
				DirectX::SimpleMath::Vector3		point;					// 直線上の任意の点
				DirectX::SimpleMath::Vector3		direction;				// 方向
			};

			// 境界ボックスAABB
			struct BoundingBoxAABB {
				DirectX::SimpleMath::Vector3 min;
				DirectX::SimpleMath::Vector3 max;
			};

			// 境界ボックスOBB
			struct BoundingBoxOBB : public BoundingBoxAABB {
				DirectX::SimpleMath::Vector3 center;
				DirectX::SimpleMath::Vector3 worldcenter;

				// 中心軸（X軸、Y軸、Z軸）
				DirectX::SimpleMath::Vector3 axisX;
				DirectX::SimpleMath::Vector3 axisY;
				DirectX::SimpleMath::Vector3 axisZ;

				// BOXサイズ
				float	lengthx;
				float	lengthy;
				float	lengthz;
			};

			// 境界カプセル
			struct BoundingCapsule {
				DirectX::SimpleMath::Vector3		startpoint;				// 開始点
				DirectX::SimpleMath::Vector3		endpoint;				// 終了点
				float		radius;					// 半径
			};

			// 球
			bool CollisionSphere(BoundingSphere p1, BoundingSphere p2);

			// AABB
			bool CollisionAABB(BoundingBoxAABB p1, BoundingBoxAABB p2);

			// make AABB
			BoundingBoxAABB SetAABB(DirectX::SimpleMath::Vector3 centerposition, float width, float height, float depth);

			// 直線と点の距離を求める
			float calcPointLineDist(
				const DirectX::SimpleMath::Vector3& point,
				const Segment& segment,
				DirectX::SimpleMath::Vector3& intersectionpoint,
				float& t);

			// 線分と直線の長さを求める
			float calcPointSegmentDist(
				const DirectX::SimpleMath::Vector3& p,
				const Segment& segment,
				DirectX::SimpleMath::Vector3& intersectionpoint,
				float& t);

			// 円柱と球の当たり判定
			bool CollisionSphereCylinder(
				BoundingSphere sphere,
				BoundingCylinder cylinder);

			// AABBと点の最近接点を求める
			void ClosestPtPointAABB(DirectX::SimpleMath::Vector3 p, BoundingBoxAABB aabb, DirectX::SimpleMath::Vector3& q);

			// AABBと点の距離を求める
			float SqDistPointAABB(DirectX::SimpleMath::Vector3 p, BoundingBoxAABB aabb);

			// AABBと球の当たり判定
			bool CollisionSphereAABB(
				BoundingSphere sphere,
				BoundingBoxAABB aabb);

			// OBBと点のもっと近い点を求める
			void ClosestPtPointOBB(DirectX::SimpleMath::Vector3 point, BoundingBoxOBB obb, DirectX::SimpleMath::Vector3& answer);

			// OBBと点の距離を求める
			float DistPointOBB(DirectX::SimpleMath::Vector3 point, BoundingBoxOBB obb);

			BoundingBoxOBB SetOBB(
				DirectX::SimpleMath::Vector3 rot,					// 姿勢（回転角度）
				DirectX::SimpleMath::Vector3 pos,					// 中心座標（ワールド）
				float width,					// 幅
				float height,					// 高さ
				float depth);					// 奥行き

			// OBBと球の当たり判定
			bool CollisionSphereOBB(
				BoundingSphere sphere,
				BoundingBoxOBB obb);

			// カプセル同士の当たり判定
			bool CollisionCapsule(BoundingCapsule p1, BoundingCapsule p2);

			// 線分と線分の最短距離を求める
			float ClosestPtSegmentSegment(
				const Segment& seg1,				// 線分１
				const Segment& seg2, 				// 線分２	
				float& s,							// 線分１の最短距離のパラメータ
				float& t,							// 線分２の最短距離のパラメータ
				DirectX::SimpleMath::Vector3& p1, 						// 線分１の最短距離の点	
				DirectX::SimpleMath::Vector3& p2);						// 線分２の最短距離の点

			// 全頂点を座標変換した後をAABB求める
			BoundingBoxAABB calcAABB(
				const std::vector<DirectX::SimpleMath::Vector3>& vertices,
				SRT transform);

			// AABBから8頂点を取得
			std::vector<DirectX::SimpleMath::Vector3> GetCorners(const BoundingBoxAABB& box);

			// 座標変換した後のAABBを求める
			BoundingBoxAABB TransformAABB(
				const BoundingBoxAABB& inAABB,
				SRT transform);

			// OBBとOBBの当たり判定
			bool CollisionOBB(
				const BoundingBoxOBB& obbA,
				const BoundingBoxOBB& obbB);

			//// BOUNDING CYLINDERを作成する
			//BoundingCylinder SetBoundingCylinder(
			//	SRT transform,		// 円柱の姿勢情報
			//	Cylinder cylinder);	// 描画用の円柱情報

			// 円柱同士の当たり判定	
			bool CollisionCylinder(
				const BoundingCylinder& Cylinder1,
				const BoundingCylinder& Cylinder2);

			// 線分上に指定した点が存在するかどうかをチェックする
			bool isPointOnSegment(
				const Segment& seg,
				const DirectX::SimpleMath::Vector3& point,
				float epsilon = 1e-6f);

			// 直線同士の最短距離を求める
			float ClosestDistanceBetweenLines(
				const Line& line1,
				const Line& line2,
				float& s, 			// line1 パラメータ（無制限）
				float& t,			// line2 パラメータ（無制限）
				DirectX::SimpleMath::Vector3& p1, 		// line1 最近接点
				DirectX::SimpleMath::Vector3& p2);		// line2 最近接点

			// 円柱同士の当たり判定精密版
			bool PreciseCylinderCollision(
				const BoundingCylinder& Cylinder1,
				const BoundingCylinder& Cylinder2);

			// 円柱同士の当たり判定(側面)
			bool CylinderSideIntersect(
				const BoundingCylinder& cylinderSide,
				const BoundingCylinder& other);

			// バウンディングカプセルを作成する
			BoundingCapsule SetBoundingCapsule(
				SRT transform,		// カプセルの姿勢情報
				float radius,		// カプセルの半径
				float height);		// カプセルの高さ

			// バウンディングスフィアを作成する add date 2025/06/28 by suzuki)
			BoundingSphere calcBSphere(
				const std::vector<DirectX::SimpleMath::Vector3>& vertices,
				SRT transform);

		} // namespace Collision
	}
}// namespace GM31::GE::Collision