#pragma once

#include <open3d/Open3D.h>
#include <memory>

/**
 * @brief Estimates surface normals for a point cloud using KD-tree search.
 *
 * Uses Open3D's hybrid KD-tree search (radius + max_nn) to fit a local tangent
 * plane at each point. Normals are oriented consistently toward the camera origin.
 */
class NormalEstimator {
public:
    /**
     * @param radius   Search radius for the local neighbourhood.
     * @param max_nn   Maximum number of neighbours to consider.
     */
    NormalEstimator(double radius = 0.1, int max_nn = 30);

    /**
     * @brief Estimate normals in-place and orient them toward (0, 0, 0).
     * @param pcd Point cloud to modify. Must have points; normals are overwritten.
     */
    void EstimateNormals(std::shared_ptr<open3d::geometry::PointCloud>& pcd) const;

    double GetRadius() const  { return radius_; }
    int    GetMaxNN()  const  { return max_nn_; }

private:
    double radius_;
    int    max_nn_;
};
