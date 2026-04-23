#include "Loader.h"

#include <open3d/io/PointCloudIO.h>
#include <stdexcept>
    
Loader::Loader(const std::string& path)
    : path_(path) {}

std::shared_ptr<open3d::geometry::PointCloud> Loader::Load() const 
{
    if (path_.empty()) 
    {
        throw std::runtime_error("[Loader] No path provided. Use LoadEagle() for the built-in dataset.");
    }

    auto pcd = std::make_shared<open3d::geometry::PointCloud>();
    if (!open3d::io::ReadPointCloud(path_, *pcd)) 
    {
        throw std::runtime_error("[Loader] Failed to read point cloud from: " + path_);
    }

    open3d::utility::LogInfo("Loaded {:d} points from '{}'",
                             static_cast<int>(pcd->points_.size()), path_);
    return pcd;
}

std::shared_ptr<open3d::geometry::PointCloud> Loader::LoadEagle() const 
{
    open3d::data::EaglePointCloud dataset;
    const std::string dataset_path = dataset.GetPath();

    auto pcd = std::make_shared<open3d::geometry::PointCloud>();
    if (!open3d::io::ReadPointCloud(dataset_path, *pcd)) 
    {
        throw std::runtime_error("[Loader] Failed to load Eagle point cloud from: " + dataset_path);
    }

    open3d::utility::LogInfo("Loaded Eagle point cloud: {:d} points", 
                             static_cast<int>(pcd->points_.size()));
    return pcd;
}
