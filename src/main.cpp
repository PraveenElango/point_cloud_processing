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

    // Perform Euclidean Clustering
    std::cout << "[PointCloudProcessor] Running DBSCAN Clustering" << std::endl;
    ClusterExtractor extractor(kDbscanEps, kDbscanMinPts);

    auto coloured = extractor.ColorClusters(pcd);
    std::cout << " [PointCloudProcessor] Clusters found: " << extractor.GetClusterCount() << "\n";
    vis.SaveRender(coloured, kRenderDir + "/03_clusters_coloured.png", "Clusters");

    auto clusters = extractor.ExtractClusters(pcd);
    for (std::size_t i = 0; i < clusters.size(); ++i) 
    {
        const std::string fname = kRenderDir + "/cluster_" + std::to_string(i) + ".png";
        vis.SaveRender(clusters[i], fname, "Cluster " + std::to_string(i));
        std::cout << " [PointCloudProcessor] Cluster " << i << ": " << clusters[i]->points_.size() << " points\n";
    }


}