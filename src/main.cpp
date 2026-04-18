#include "Loader.h"
#include "Visualizer.h"
#include "Preprocessor.h"
#include "NormalEstimator.h"

#include <open3d/Open3D.h>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main(int argc, char* argv[]) 
{
    // Configuration parameters
    const double kVoxelSize   = 0.05;
    const double kNormalRadius = 0.15;
    const int    kNormalMaxNN  = 30;

    // Load the point cloud
    std::cout << "[PointCloudProcessor] Loading Eagle Point Cloud." << std::endl;
    Loader loader;
    auto pcd = loader.loadEagle();

    std::cout << "[PointCloudProcessor] Points Loaded: " << pcd->points_.size() << std::endl;

    // Visualise the point cloud
    Visualizer vis;
    vis.SaveRender(pcd, kRenderDir + "/00_raw.png", "Raw Eagle Point Cloud"); 

    // Downsample and save the point cloud
    std::cout << "[PointCloudProcessor] Performing voxel downsampling with voxel size = " << kVoxelSize << std::endl;
    Preprocessor preprocessor(kVoxelSize);
    auto downsampled = preprocessor.VoxelDownsample(pcd);
    std::cout << "[PointCloudProcessor] Points after downsample: " << downsampled->points_.size() << "\n";

    vis.SaveRender(downsampled, kRenderDir + "/01_downsampled.png", "Downsampled");

    // Estimate surface normals of the downsampled point cloud
    NormalEstimator normal_estimator(kNormalRadius, kNormalMaxNN);
    normal_estimator.EstimateNormals(downsampled);
    std::cout << "[PointCloudProcessor] Normals computed: " << downsampled->normals_.size() << "\n";

    vis.SaveRender(downsampled, kRenderDir + "/02_normals.png", "Surface Normals", true);


}