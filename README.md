# Point Cloud Processing Pipeline

A modular C++17 pipeline built on [Open3D](https://www.open3d.org/) that loads the Eagle point cloud dataset, applies voxel downsampling, estimates surface normals, and performs Euclidean (DBSCAN) clustering with per-cluster colour visualisation. Pipeline parameters are loaded from a YAML config file.

---

## Renders

| Raw | Downsampled | Surface Normals | Clusters |
|:---:|:-----------:|:---------------:|:--------:|
| ![Raw](renders/00_raw.png) | ![Downsampled](renders/01_downsampled.png) | ![Normals](renders/02_normals.png) | ![Clusters](renders/03_clusters_coloured.png) |

> Renders are generated at runtime and saved to `renders/`. See **Running** below.

---

## Architecture

![UML Class Diagram](uml_diagram.png)

### Classes

| Class | Responsibility |
|---|---|
| `PointCloudProcessor` | Top-level orchestrator. Owns all pipeline components, loads config, and sequences the pipeline stages via `Run()`. |
| `Loader` | Reads point clouds from disk or the Open3D `EaglePointCloud` dataset. |
| `Preprocessor` | Reduces point density via voxel grid downsampling while preserving geometric structure. |
| `NormalEstimator` | Fits local tangent planes using hybrid KD-tree search and orients normals toward the origin. |
| `ClusterExtractor` | Runs DBSCAN to separate the scene into components; supports per-cluster extraction and colour assignment. |
| `Visualizer` | Captures off-screen renders of each pipeline stage and writes them to PNG files. |

`main.cpp` constructs a `PointCloudProcessor::Config` from `config.yaml` and calls `Run()`. All pipeline logic lives in `PointCloudProcessor`.

---

## Project Structure

```
point_cloud_pipeline/
├── CMakeLists.txt
├── config.yaml
├── README.md
├── uml_diagram.png
├── .devcontainer/
│   ├── Dockerfile
│   └── devcontainer.json
├── include/
│   ├── PointCloudProcessor.h
│   ├── Loader.h
│   ├── Preprocessor.h
│   ├── NormalEstimator.h
│   ├── ClusterExtractor.h
│   └── Visualizer.h
├── src/
│   ├── PointCloudProcessor.cpp
│   ├── Loader.cpp
│   ├── Preprocessor.cpp
│   ├── NormalEstimator.cpp
│   ├── ClusterExtractor.cpp
│   ├── Visualizer.cpp
│   └── main.cpp
└── tests/
    └── test_pipeline.cpp
```

---

## Quickstart — Dev Container (recommended)

The easiest way to build and run the project is inside the provided VS Code Dev Container, which pre-installs Open3D, GTest, yaml-cpp, CMake, and all system dependencies automatically.

**Prerequisites:** [Docker](https://docs.docker.com/get-docker/) + [VS Code](https://code.visualstudio.com/) + [Dev Containers extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)

```bash
# 1. Clone the repo
git clone <your-repo-url>
cd point_cloud_pipeline

# 2. Open in VS Code and reopen in container
code .
# The container builds the project automatically via postCreateCommand.

# 3. Run the pipeline (inside the container terminal)
cd /workspace/build
xvfb-run -a ./point_cloud_pipeline

# 4. Run the tests
cd /workspace/build
./run_tests
```

Renders are written to `/workspace/renders/` and are accessible from your host via the bind mount.

---

## Dependencies

| Dependency | Version | Purpose |
|---|---|---|
| [Open3D](https://www.open3d.org/docs/release/compilation.html) | 0.18.0 | Point cloud I/O, geometry processing, visualisation |
| [yaml-cpp](https://github.com/jbeder/yaml-cpp) | system | YAML config file parsing |
| [Google Test](https://github.com/google/googletest) | ≥ 1.11 | Unit testing |
| CMake | ≥ 3.18 | Build system |
| C++17 compiler | GCC 11+ | Language standard |

All dependencies are installed automatically inside the dev container.

---

## Building Manually (without dev container)

```bash
git clone <your-repo-url>
cd point_cloud_pipeline
mkdir build && cd build
cmake .. -GNinja -DCMAKE_BUILD_TYPE=Release -DOpen3D_DIR=<path/to/Open3D/cmake>
ninja -j$(nproc)
```

To rebuild after source changes:
```bash
cd /workspace/build
ninja -j$(nproc)
```

To clean rebuild:
```bash
rm -rf /workspace/build
mkdir -p /workspace/build && cd /workspace/build
cmake .. -GNinja -DCMAKE_BUILD_TYPE=Release -DOpen3D_DIR=/opt/open3d/lib/cmake/Open3D
ninja -j$(nproc)
```

---

## Running

### Pipeline

```bash
# From the build directory — uses config.yaml by default:
xvfb-run -a ./point_cloud_pipeline

# Or pass a custom config path:
xvfb-run -a ./point_cloud_pipeline /path/to/custom_config.yaml
```

Renders are saved to the `render_dir` specified in `config.yaml` (default: `renders/`).

#### Headless / SSH environments

The `Visualizer` uses Open3D's `Visualizer::CaptureScreenImage`, which requires an X display. On headless systems (including the dev container), use `xvfb-run`:

```bash
xvfb-run -a ./point_cloud_pipeline
```

### Tests

```bash
cd /workspace/build
./run_tests

# Or via CMake test runner:
ctest --output-on-failure
```

---

## Configuration

All pipeline parameters are set in `config.yaml` in the project root. The file is automatically copied to the build directory by CMake.

```yaml
voxel_size: 0.05        # Voxel grid cell size for downsampling
normal_radius: 0.15     # KD-tree search radius for normal estimation
normal_max_nn: 30       # Max neighbours for normal estimation
dbscan_eps: 0.08        # DBSCAN neighbourhood radius
dbscan_min_pts: 15      # DBSCAN minimum core-point density
render_dir: "renders"   # Output directory for PNG renders
```

### Parameter derivation

Parameters were derived empirically from the Eagle point cloud geometry:

- **`voxel_size = 0.05`**: The object extent is ~9 units tall. 0.05 (~0.5% of extent) produces visible downsampling while preserving surface detail, as confirmed by visual inspection of the render.
- **`normal_radius = 0.15`**: Set to 3× the voxel size, covering a neighbourhood large enough for stable plane fitting while respecting surface curvature.
- **`dbscan_eps = 0.08`**: Derived from a nearest-neighbour distance analysis on the downsampled cloud. Mean NN distance was 0.032 and the 95th percentile was 0.044 — eps is set to ~2× the 95th percentile to reliably connect dense surface regions while splitting on real gaps.

```
Mean NN dist: 0.0316
95th pct:     0.0443
Max NN dist:  0.0908
```

### Note on clustering results

The Eagle point cloud is a single continuous wooden sculpture with no physical gaps larger than 0.08 units (only 2 out of ~100K points have a nearest neighbour beyond 0.08 units). DBSCAN correctly identifies it as **one cluster** — this is the geometrically accurate result, not a parameter tuning failure. The unit tests validate clustering correctness using synthetic two-blob clouds with known spatial separation.

---

## Tests

Five unit tests cover the core processing stages:

| Test | Validates |
|---|---|
| `VoxelDownsampleReducesPointCount` | Downsampled cloud has strictly fewer points than the input |
| `ProducesMultipleClusters` | Two spatially separated blobs produce ≥ 2 clusters |
| `NormalsPopulated` | Every point receives a normal after estimation |
| `RejectsNonPositiveVoxelSize` | `Preprocessor` throws on invalid configuration |
| `ColorClustersPreservesPointCount` | Coloured cloud retains the same point and colour count |