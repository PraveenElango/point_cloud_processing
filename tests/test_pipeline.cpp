#include <gtest/gtest.h>

#include "Preprocessor.h"
#include "ClusterExtractor.h"
#include "NormalEstimator.h"
#include "Loader.h"

#include <open3d/Open3D.h>
#include <cstdlib>

static std::shared_ptr<open3d::geometry::PointCloud>
MakeDenseCloud(int n, Eigen::Vector3d centre = {0, 0, 0}, double spread = 0.01) {
    auto pcd = std::make_shared<open3d::geometry::PointCloud>();
    pcd->points_.reserve(n);
    for (int i = 0; i < n; ++i) {
        pcd->points_.push_back(centre + spread * Eigen::Vector3d(
            (double)std::rand() / RAND_MAX,
            (double)std::rand() / RAND_MAX,
            (double)std::rand() / RAND_MAX));
    }
    return pcd;
}

// Test 1: Voxel downsampling reduces point count
TEST(PreprocessorTest, VoxelDownsampleReducesPointCount) {

    auto pcd = MakeDenseCloud(5000, {0, 0, 0}, 0.05);
    const std::size_t before = pcd->points_.size();

    Preprocessor preprocessor(0.01);
    auto downsampled = preprocessor.VoxelDownsample(pcd);

    EXPECT_LT(downsampled->points_.size(), before)
        << "Downsampled cloud should have fewer points than the original.";
    EXPECT_GT(downsampled->points_.size(), 0u)
        << "Downsampled cloud should not be empty.";
}

// Test 2: Clustering produces more than one segment
TEST(ClusterExtractorTest, ProducesMultipleClusters) {
    auto pcd = std::make_shared<open3d::geometry::PointCloud>();

    auto blob1 = MakeDenseCloud(300, {0.0, 0.0, 0.0}, 0.005);
    auto blob2 = MakeDenseCloud(300, {1.0, 1.0, 1.0}, 0.005);

    pcd->points_.insert(pcd->points_.end(),
                        blob1->points_.begin(), blob1->points_.end());
    pcd->points_.insert(pcd->points_.end(),
                        blob2->points_.begin(), blob2->points_.end());

    ClusterExtractor extractor(0.02, 5);
    auto clusters = extractor.ExtractClusters(pcd);

    EXPECT_GT(clusters.size(), 1u)
        << "Two spatially separated blobs should produce at least 2 clusters.";
    EXPECT_EQ(extractor.GetClusterCount(), static_cast<int>(clusters.size()));
}

// Test 3: Normal estimation populates the normals vector
TEST(NormalEstimatorTest, NormalsPopulated) {
    auto pcd = MakeDenseCloud(500, {0, 0, 0}, 0.1);

    NormalEstimator estimator(0.05, 20);
    estimator.EstimateNormals(pcd);

    EXPECT_EQ(pcd->normals_.size(), pcd->points_.size())
        << "Every point should have a corresponding normal.";
    EXPECT_TRUE(pcd->HasNormals());
}

// Test 4: Preprocessor rejects invalid voxel size
TEST(PreprocessorTest, RejectsNonPositiveVoxelSize) {
    EXPECT_THROW(Preprocessor(-0.01), std::invalid_argument);
    EXPECT_THROW(Preprocessor(0.0),   std::invalid_argument);
}

// Test 5: ColorClusters returns same point count as input
TEST(ClusterExtractorTest, ColorClustersPreservesPointCount) {
    auto pcd = std::make_shared<open3d::geometry::PointCloud>();
    auto blob1 = MakeDenseCloud(200, {0.0, 0.0, 0.0}, 0.005);
    auto blob2 = MakeDenseCloud(200, {1.0, 1.0, 1.0}, 0.005);
    pcd->points_.insert(pcd->points_.end(),
                        blob1->points_.begin(), blob1->points_.end());
    pcd->points_.insert(pcd->points_.end(),
                        blob2->points_.begin(), blob2->points_.end());

    ClusterExtractor extractor(0.02, 5);
    auto coloured = extractor.ColorClusters(pcd);

    EXPECT_EQ(coloured->points_.size(), pcd->points_.size());
    EXPECT_EQ(coloured->colors_.size(), pcd->points_.size());
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
