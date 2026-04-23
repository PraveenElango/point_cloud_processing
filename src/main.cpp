#include "PointCloudProcessor.h"
#include <open3d/Open3D.h>
#include <iostream>

int main(int argc, char* argv[]) {
    open3d::utility::SetVerbosityLevel(open3d::utility::VerbosityLevel::Info);

    const std::string config_path = (argc > 1) ? argv[1] : "config.yaml";

    PointCloudProcessor::Config config;
    try {
        config = PointCloudProcessor::Config::FromYaml(config_path);
        std::cout << "[Config] Loaded from: " << config_path << "\n";
    } catch (const std::exception& e) {
        std::cerr << "[Config] Failed to load '" << config_path
                  << "': " << e.what() << " — using defaults.\n";
    }

    PointCloudProcessor processor(config);
    processor.Run();
    return 0;
}