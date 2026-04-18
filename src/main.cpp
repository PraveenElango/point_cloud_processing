#include "Loader.h"

#include <open3d/Open3D.h>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main(int argc, char* argv[]) 
{
    std::cout << "[PointCloudProcessor] Loading Eagle Point Cloud." << std::endl;
    Loader loader;
    auto pcd = loader.loadEagle();

    std::cout << "[PointCloudProcessor] Points Loaded: " << pcd->points_.size() << std::endl;
}