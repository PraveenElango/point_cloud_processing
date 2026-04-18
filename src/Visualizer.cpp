#include "Visualizer.h"

#include <stdexcept>

Visualizer::Visualizer(int width, int height)
    : width_(width), height_(height) {}

void Visualizer::SaveRender(
    const std::shared_ptr<open3d::geometry::PointCloud>& pcd,
    const std::string& filename,
    const std::string& window_title,
    bool show_normals) const 
{

    if (!pcd || pcd->IsEmpty()) 
    {
        throw std::invalid_argument("[Visualizer] cannot render null or empty point cloud.");
    }

    open3d::visualization::Visualizer vis;

    vis.CreateVisualizerWindow(window_title, width_, height_,
                               0, 0, false);
    vis.AddGeometry(pcd);

    auto& opt = vis.GetRenderOption();

    // Larger point size for normal visualisation
    opt.point_size_            = show_normals ? 3.0 : 1.5;
    opt.background_color_      = Eigen::Vector3d(0.05, 0.05, 0.05);
    opt.show_coordinate_frame_ = false;
    opt.point_show_normal_ = show_normals;

    if (show_normals) 
    {
        opt.point_color_option_ = open3d::visualization::RenderOption::PointColorOption::Normal;
    }

    vis.UpdateGeometry();

    // Pump the render loop to ensure geometry is fully drawn
    for (int i = 0; i < 5; ++i) 
    {
        vis.PollEvents();
        vis.UpdateRender();
    }

    // Fit camera to bounding box
    vis.ResetViewPoint(true);

    for (int i = 0; i < 5; ++i) {
        vis.PollEvents();
        vis.UpdateRender();
    }

    vis.CaptureScreenImage(filename, /*do_render=*/true);

    vis.DestroyVisualizerWindow();
    open3d::utility::LogInfo("Saved render -> '{}'", filename);
}