#include "PointCloudProcessor.h"

#include <yaml-cpp/yaml.h>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

PointCloudProcessor::Config PointCloudProcessor::Config::FromYaml(const std::string& path) 
{
    YAML::Node node = YAML::LoadFile(path);
    Config cfg;
    if (node["voxel_size"])     cfg.voxel_size     = node["voxel_size"].as<double>();
    if (node["normal_radius"])  cfg.normal_radius   = node["normal_radius"].as<double>();
    if (node["normal_max_nn"])  cfg.normal_max_nn   = node["normal_max_nn"].as<int>();
    if (node["dbscan_eps"])     cfg.dbscan_eps      = node["dbscan_eps"].as<double>();
    if (node["dbscan_min_pts"]) cfg.dbscan_min_pts  = node["dbscan_min_pts"].as<int>();
    if (node["render_dir"])     cfg.render_dir      = node["render_dir"].as<std::string>();
    return cfg;
}

PointCloudProcessor::PointCloudProcessor(const Config& config)
    : config_(config)
    , preprocessor_(config.voxel_size)
    , normal_estimator_(config.normal_radius, config.normal_max_nn)
    , extractor_(config.dbscan_eps, config.dbscan_min_pts) {}

void PointCloudProcessor::Run() 
{
    fs::create_directories(config_.render_dir);
    Load();
    Downsample();
    EstimateNormals();
    Cluster();
}

void PointCloudProcessor::Load() 
{
    std::cout << "[PointCloudProcessor] Loading Eagle Point Cloud.\n";
    pcd_ = loader_.LoadEagle();
    std::cout << "[PointCloudProcessor] Points loaded: "
              << pcd_->points_.size() << std::endl;
    visualizer_.SaveRender(pcd_,
                           config_.render_dir + "/00_raw.png",
                           "Raw Eagle Point Cloud");
}

void PointCloudProcessor::Downsample() 
{
    std::cout << "[PointCloudProcessor] Voxel downsampling (voxel_size="
              << config_.voxel_size << ")." << std::endl;
    downsampled_ = preprocessor_.VoxelDownsample(pcd_);
    std::cout << "[PointCloudProcessor] Points after downsample: "
              << downsampled_->points_.size() << std::endl;
    visualizer_.SaveRender(downsampled_,
                           config_.render_dir + "/01_downsampled.png",
                           "Downsampled");
}

void PointCloudProcessor::EstimateNormals() 
{
    std::cout << "[PointCloudProcessor] Estimating surface normals.\n";
    normal_estimator_.EstimateNormals(downsampled_);
    std::cout << "[PointCloudProcessor] Normals computed: "
              << downsampled_->normals_.size() << std::endl;
    visualizer_.SaveRender(downsampled_,
                           config_.render_dir + "/02_normals.png",
                           "Surface Normals",
                           true);
}

void PointCloudProcessor::Cluster() 
{
    std::cout << "[PointCloudProcessor] Running DBSCAN clustering.\n";

    auto coloured = extractor_.ColorClusters(pcd_);
    std::cout << "[PointCloudProcessor] Clusters found: "
              << extractor_.GetClusterCount() << std::endl;
    visualizer_.SaveRender(coloured,
                           config_.render_dir + "/03_clusters_coloured.png",
                           "Clusters");

    auto clusters = extractor_.ExtractClusters(pcd_);
    for (std::size_t i = 0; i < clusters.size(); ++i) 
    {
        const std::string fname = config_.render_dir + "/cluster_"
                                  + std::to_string(i) + ".png";
        visualizer_.SaveRender(clusters[i], fname, "Cluster " + std::to_string(i));
        std::cout << "[PointCloudProcessor] Cluster " << i << ": "
                  << clusters[i]->points_.size() << " points" << std::endl;
    }
}