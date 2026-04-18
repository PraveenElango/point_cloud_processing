#pragma once

#include <open3d/Open3D.h>
#include <memory>

/**
 * @brief Handles geometric preprocessing of point clouds.
 *
 * Currently supports voxel grid downsampling, which reduces point density
 * while preserving the overall geometric structure of the cloud.
 */
class Preprocessor {
public:
    /**
     * @param voxel_size Side length of each voxel cell (in scene units).
     *                   Smaller values preserve more detail; larger values
     *                   produce more aggressive downsampling.
     */
    explicit Preprocessor(double voxel_size = 0.005);

    /**
     * @brief Apply voxel grid downsampling.
     * @param pcd Input point cloud (not modified).
     * @return New downsampled point cloud.
     */
    std::shared_ptr<open3d::geometry::PointCloud> VoxelDownsample(
        const std::shared_ptr<open3d::geometry::PointCloud>& pcd) const;

    double GetVoxelSize() const { return voxel_size_; }
    void   SetVoxelSize(double size) { voxel_size_ = size; }

private:
    double voxel_size_;
};
