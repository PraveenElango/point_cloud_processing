#pragma once

#include <open3d/Open3D.h>
#include <memory>
#include <string>

/**
 * @brief Renders point clouds to image files for documentation and debugging.
 *
 * Uses Open3D's off-screen Visualizer to capture PNG snapshots at each
 * pipeline stage. On headless systems, run with `xvfb-run` (see README).
 */
class Visualizer {
public:
    /**
     * @param width   Render width in pixels.
     * @param height  Render height in pixels.
     */
    Visualizer(int width = 1280, int height = 720);

    /**
     * @brief Render a point cloud and save it to a PNG file.
     *
     * Fits the camera to the geometry before capturing. The window is
     * created invisible so it does not interrupt a running pipeline.
     *
     * @param pcd          Point cloud to render.
     * @param filename     Output path (e.g. "renders/downsampled.png").
     * @param window_title Window title used in the render context.
     */
    void SaveRender(
        const std::shared_ptr<open3d::geometry::PointCloud>& pcd,
        const std::string& filename,
        const std::string& window_title = "Point Cloud",
        bool show_normals = false) const;

    int GetWidth()  const { return width_;  }
    int GetHeight() const { return height_; }

private:
    int width_;
    int height_;
};
