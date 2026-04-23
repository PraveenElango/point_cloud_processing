#pragma once

#include <open3d/Open3D.h>
#include <memory>
#include <vector>

/**
 * @brief Performs Euclidean (DBSCAN) clustering on a point cloud.
 *
 * Wraps Open3D's ClusterDBSCAN to identify spatially separated components.
 * Supports both per-cluster extraction and in-place colour assignment for
 * easy visualisation.
 */
class ClusterExtractor {
public:
    /**
     * @param eps        DBSCAN neighbourhood radius.
     * @param min_points Minimum points required to form a core point.
     */
    ClusterExtractor(double eps = 0.02, int min_points = 10);

    /**
     * @brief Segment the cloud into individual clusters.
     *
     * Noise points (label == -1) are discarded. Each returned cloud contains
     * the points belonging to a single cluster.
     *
     * @param pcd Input point cloud.
     * @return Vector of per-cluster point clouds (sorted descending by size).
     */
    std::vector<std::shared_ptr<open3d::geometry::PointCloud>> ExtractClusters(
        const std::shared_ptr<open3d::geometry::PointCloud>& pcd);

    /**
     * @brief Assign a unique colour to each cluster and return a coloured copy.
     *
     * Noise points are coloured black. The returned cloud has the same point
     * ordering as the input.
     *
     * @param pcd Input point cloud.
     * @return New point cloud with per-cluster RGB colours.
     */
    std::shared_ptr<open3d::geometry::PointCloud> ColorClusters(
        const std::shared_ptr<open3d::geometry::PointCloud>& pcd);

    int GetClusterCount() const { return cluster_count_; }

private:
    double eps_;
    int    min_points_;
    int    cluster_count_ = 0;

    /// Deterministic palette of visually distinct colours.
    static const std::vector<Eigen::Vector3d> kPalette;
};
