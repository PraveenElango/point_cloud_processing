#include "ClusterExtractor.h"

#include <algorithm>
#include <stdexcept>

// Deterministic, visually distinct colours for up to N clusters.
const std::vector<Eigen::Vector3d> ClusterExtractor::kPalette = 
{
    {1.00, 0.20, 0.20},  // red
    {0.20, 0.60, 1.00},  // blue
    {0.20, 0.85, 0.40},  // green
    {1.00, 0.80, 0.10},  // yellow
    {0.90, 0.40, 0.90},  // magenta
    {0.10, 0.90, 0.90},  // cyan
    {1.00, 0.55, 0.10},  // orange
    {0.60, 0.30, 0.80},  // purple
};

ClusterExtractor::ClusterExtractor(double eps, int min_points)
    : eps_(eps), min_points_(min_points) 
{
    if (eps_ <= 0.0)        throw std::invalid_argument("ClusterExtractor: eps must be positive.");
    if (min_points_ <= 0)   throw std::invalid_argument("ClusterExtractor: min_points must be positive.");
}

std::vector<std::shared_ptr<open3d::geometry::PointCloud>>
ClusterExtractor::ExtractClusters(
    const std::shared_ptr<open3d::geometry::PointCloud>& pcd) 
{

    if (!pcd || pcd->IsEmpty()) 
    {
        throw std::invalid_argument("ClusterExtractor: input point cloud is null or empty.");
    }

    const std::vector<int> labels = pcd->ClusterDBSCAN(eps_, min_points_, false);

    // Find the max label to determine cluster count (-1 = noise).
    const int max_label = *std::max_element(labels.begin(), labels.end());
    cluster_count_ = max_label + 1;

    open3d::utility::LogInfo(
        "ClusterDBSCAN: {:d} clusters found (eps={:.4f}, min_points={:d})",
        cluster_count_, eps_, min_points_);

    // Build per-cluster point clouds.
    std::vector<std::shared_ptr<open3d::geometry::PointCloud>> clusters(cluster_count_);
    for (int i = 0; i < cluster_count_; ++i) 
    {
        clusters[i] = std::make_shared<open3d::geometry::PointCloud>();
    }

    for (std::size_t i = 0; i < labels.size(); ++i) 
    {
        if (labels[i] < 0) continue;  
        clusters[labels[i]]->points_.push_back(pcd->points_[i]);
        if (pcd->HasColors()) 
        {
            clusters[labels[i]]->colors_.push_back(pcd->colors_[i]);
        }
        if (pcd->HasNormals()) 
        {
            clusters[labels[i]]->normals_.push_back(pcd->normals_[i]);
        }
    }

    // Sort descending by point count for convenience.
    std::sort(clusters.begin(), clusters.end(),
        [](const auto& a, const auto& b) {
            return a->points_.size() > b->points_.size();
        });

    return clusters;
}

std::shared_ptr<open3d::geometry::PointCloud>
ClusterExtractor::ColorClusters(
    const std::shared_ptr<open3d::geometry::PointCloud>& pcd) 
{

    if (!pcd || pcd->IsEmpty()) 
    {
        throw std::invalid_argument("ClusterExtractor: input point cloud is null or empty.");
    }

    const std::vector<int> labels = pcd->ClusterDBSCAN(eps_, min_points_, false);

    const int max_label = *std::max_element(labels.begin(), labels.end());
    cluster_count_ = max_label + 1;

    auto coloured = std::make_shared<open3d::geometry::PointCloud>();
    coloured->points_ = pcd->points_;
    coloured->colors_.resize(pcd->points_.size());

    for (std::size_t i = 0; i < labels.size(); ++i) 
    {
        if (labels[i] < 0)
            coloured->colors_[i] = {0.0, 0.0, 0.0}; 
        else 
            coloured->colors_[i] = kPalette[labels[i] % kPalette.size()];
    }

    return coloured;
}
