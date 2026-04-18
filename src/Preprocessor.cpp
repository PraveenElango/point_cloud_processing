#include "Preprocessor.h"

#include <stdexcept>

Preprocessor::Preprocessor(double voxel_size)
    : voxel_size_(voxel_size) 
{
    if (voxel_size_ <= 0.0) {
        throw std::invalid_argument("[Preprocessor] The voxel_size must be positive.");
    }
}

std::shared_ptr<open3d::geometry::PointCloud> Preprocessor::VoxelDownsample(
    const std::shared_ptr<open3d::geometry::PointCloud>& pcd) const 
{

    if (!pcd || pcd->IsEmpty()) {
        throw std::invalid_argument("[Preprocessor] Input point cloud is null or empty.");
    }

    const std::size_t before = pcd->points_.size();
    auto downsampled = pcd->VoxelDownSample(voxel_size_);
    const std::size_t after  = downsampled->points_.size();

    open3d::utility::LogInfo(
        "VoxelDownsample: {:d} -> {:d} points (voxel_size={:.4f})",
        static_cast<int>(before), static_cast<int>(after), voxel_size_);

    return downsampled;
}
