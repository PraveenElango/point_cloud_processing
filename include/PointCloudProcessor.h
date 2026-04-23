#pragma once

#include "Loader.h"
#include "Preprocessor.h"
#include "NormalEstimator.h"
#include "ClusterExtractor.h"
#include "Visualizer.h"

#include <open3d/Open3D.h>
#include <yaml-cpp/yaml.h>
#include <string>

class PointCloudProcessor {
public:
    struct Config {
        double voxel_size     = 0.05;
        double normal_radius  = 0.15;
        int    normal_max_nn  = 30;
        double dbscan_eps     = 0.08;
        int    dbscan_min_pts = 15;
        std::string render_dir = "renders";

        static Config FromYaml(const std::string& path);
    };

    explicit PointCloudProcessor(const Config& config);

    void Run();

private:
    void Load();
    void Downsample();
    void EstimateNormals();
    void Cluster();

    Config config_;

    Loader           loader_;
    Preprocessor     preprocessor_;
    NormalEstimator  normal_estimator_;
    ClusterExtractor extractor_;
    Visualizer       visualizer_;

    std::shared_ptr<open3d::geometry::PointCloud> pcd_;
    std::shared_ptr<open3d::geometry::PointCloud> downsampled_;
};