#pragma once

#include <open3d/Open3D.h>
#include <memory>
#include <string>

/**
 * @brief Responsible for loading point cloud data from disk or Open3D datasets.
 *
 * Wraps Open3D's data module and IO utilities to provide a clean interface
 * for ingesting point cloud files into the processing pipeline.
 */
class Loader {
public:
    /**
     * @brief Construct with an explicit file path.
     * @param path Path to a .pcd, .ply, or other supported file. If empty,
     *             LoadEagle() should be used instead.
     */
    explicit Loader(const std::string& path = "");

    /**
     * @brief Load point cloud from the path provided at construction.
     * @return Shared pointer to the loaded PointCloud.
     * @throws std::runtime_error if loading fails.
     */
    std::shared_ptr<open3d::geometry::PointCloud> Load() const;

    /**
     * @brief Load Open3D's built-in Eagle point cloud dataset.
     * @return Shared pointer to the loaded PointCloud.
     */
    std::shared_ptr<open3d::geometry::PointCloud> LoadEagle() const;

    const std::string& GetPath() const { return path_; }

private:
    std::string path_;
};
