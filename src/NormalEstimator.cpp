#include "NormalEstimator.h"

#include <stdexcept>

NormalEstimator::NormalEstimator(double radius, int max_nn)
    : radius_(radius), max_nn_(max_nn) {
    if (radius_ <= 0.0) throw std::invalid_argument("NormalEstimator: radius must be positive.");
    if (max_nn_ <= 0)   throw std::invalid_argument("NormalEstimator: max_nn must be positive.");
}

void NormalEstimator::EstimateNormals(
    std::shared_ptr<open3d::geometry::PointCloud>& pcd) const {

    if (!pcd || pcd->IsEmpty()) {
        throw std::invalid_argument("NormalEstimator: input point cloud is null or empty.");
    }

    pcd->EstimateNormals(
        open3d::geometry::KDTreeSearchParamHybrid(radius_, max_nn_));

    // Orient normals consistently toward the camera origin.
    pcd->OrientNormalsTowardsCameraLocation(Eigen::Vector3d(0, 0, 0));

    open3d::utility::LogInfo(
        "EstimateNormals: {:d} normals computed (radius={:.4f}, max_nn={:d})",
        static_cast<int>(pcd->normals_.size()), radius_, max_nn_);
}
