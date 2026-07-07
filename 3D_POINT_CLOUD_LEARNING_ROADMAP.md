# 3D 点云学习路线与资料

更新日期：2026-07-07

这份路线面向想系统学习 3D 点云的人：从数学、编程和点云基础开始，逐步进入传统点云算法、深度学习、自动驾驶/机器人数据集、标注工具和工程落地。建议不要一开始就追论文榜单，先把“能读、能看、能处理、能训练、能部署一个小任务”跑通。

## 0. 学习目标

学完后应能做到：

- 理解点云数据来自哪里：LiDAR、RGB-D、双目/多目重建、摄影测量、仿真。
- 熟悉点云常见格式：TXT/CSV、PLY、PCD、LAS/LAZ、BIN、ROS PointCloud2。
- 掌握基础处理：坐标变换、滤波、降采样、法线估计、聚类、分割、配准、重建。
- 能使用 Open3D/PCL 做点云读写、可视化和算法验证。
- 能读懂 PointNet、PointNet++、VoxelNet、SECOND、PointPillars、PV-RCNN 等经典方法的大意。
- 能用 KITTI、nuScenes、SemanticKITTI 等数据集跑一个检测或分割 baseline。
- 能做一个可展示作品：点云查看器、点云标注工具、地面分割、障碍物检测、3D 框可视化或简单模型训练。

## 1. 预备基础

### 1.1 数学基础

重点不是刷题，而是能读懂点云算法里的公式和坐标关系。

必学内容：

- 线性代数：向量、矩阵、特征值/特征向量、SVD、PCA。
- 空间几何：点、线、平面、法向量、距离、投影。
- 刚体变换：旋转矩阵、欧拉角、四元数、齐次坐标、坐标系变换。
- 概率统计：高斯分布、协方差、RANSAC、最小二乘。
- 优化基础：梯度下降、非线性最小二乘、鲁棒损失。

推荐资料：

- 3Blue1Brown《线性代数的本质》：适合建立直觉。
- Gilbert Strang《Introduction to Linear Algebra》：适合系统补线代。
- Ethan Eade《Lie Groups for 2D and 3D Transformations》：适合入门 SE(3)、SO(3)。
- Ceres Solver 官方文档：https://ceres-solver.org/

练习：

- 手写一个点云刚体变换函数：输入点集和 4x4 矩阵，输出变换后的点。
- 用 PCA 估计一小片点云的法向量。
- 用 RANSAC 拟合平面，过滤地面点。

### 1.2 编程基础

如果目标偏工程和算法落地，建议 Python + C++ 都学；如果先做算法验证，Python 优先。

必学内容：

- Python：NumPy、Matplotlib、Open3D、PyTorch。
- C++：现代 C++ 基础、STL、Eigen、CMake。
- 工程工具：Git、Conda/venv、vcpkg、Docker 基础。
- 可视化：Open3D Visualizer、PCL Visualizer、Qt/OpenGL 或 WebGL/Three.js。

推荐资料：

- NumPy 官方文档：https://numpy.org/doc/
- PyTorch 官方教程：https://pytorch.org/tutorials/
- Eigen 官方文档：https://eigen.tuxfamily.org/dox/
- CMake 官方教程：https://cmake.org/cmake/help/latest/guide/tutorial/
- Qt 文档：https://doc.qt.io/

练习：

- 写一个 Python 脚本读取 `x y z r g b` 文本点云并显示。
- 写一个 C++/CMake 小程序读取 PCD 或 PLY。
- 把同一个点云分别用 Python/Open3D 和 C++/PCL 可视化。

## 2. 点云基础入门

### 2.1 数据表达

必学内容：

- 点云本质：无序点集，不是规则图像网格。
- 点属性：XYZ、RGB、intensity、ring、timestamp、semantic label、instance id。
- 有序点云与无序点云：RGB-D 相机常见有序点云，LiDAR 常见无序或按扫描线组织。
- 常见格式：
  - PCD：PCL 常用格式。
  - PLY：几何/颜色数据常用格式。
  - LAS/LAZ：测绘、航测、激光扫描常用格式。
  - KITTI `.bin`：通常为 float32 的 `x y z intensity`。
  - ROS `sensor_msgs/PointCloud2`：机器人系统常用消息格式。

推荐资料：

- PCL tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/
- Open3D point cloud tutorial：https://www.open3d.org/docs/release/tutorial/geometry/pointcloud.html
- LAS specification：https://www.asprs.org/divisions-committees/lidar-division/laser-las-file-format-exchange-activities

练习：

- 下载一个 PLY/PCD 点云，显示、旋转、缩放。
- 写格式转换：TXT -> PLY，PLY -> NumPy `.npy`。
- 统计点云的包围盒、点数、坐标范围、平均点间距。

### 2.2 传感器与坐标系

必学内容：

- LiDAR 原理：扫描线、回波、强度、距离噪声、遮挡。
- RGB-D 原理：深度图、相机内参、像素反投影到 3D。
- 坐标系：sensor、vehicle/base_link、camera、world/map。
- 外参标定：不同传感器之间的刚体变换。
- 时间同步：运动平台上的点云畸变和 deskew。

推荐资料：

- ROS 2 tf2 文档：https://docs.ros.org/
- KITTI calibration files 说明：https://www.cvlibs.net/datasets/kitti/
- nuScenes tutorials：https://www.nuscenes.org/tutorials/

练习：

- 给定相机内参和深度图，生成点云。
- 给定 LiDAR 到相机外参，把点云投影到图像上。
- 手动构造 vehicle -> lidar -> camera 的坐标变换链。

## 3. 传统点云算法主线

这一阶段建议用 Open3D 快速验证，用 PCL 学工程化和 C++ 生态。

### 3.1 滤波与降采样

必学内容：

- PassThrough：按坐标范围裁剪。
- VoxelGrid：体素降采样。
- Statistical Outlier Removal：统计离群点过滤。
- Radius Outlier Removal：半径邻域过滤。
- 坐标裁剪、ROI、强度过滤。

推荐资料：

- PCL Filtering tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#filtering
- Open3D geometry tutorial：https://www.open3d.org/docs/release/tutorial/geometry/

练习：

- 对原始点云做体素降采样，比较不同 voxel size 的速度和细节。
- 对噪声点云做离群点过滤，观察误删和漏删。

### 3.2 邻域搜索与空间索引

必学内容：

- KNN、Radius Search。
- KD-Tree、Octree、Voxel Hash。
- 邻域半径与点密度的关系。
- 空间索引对法线、聚类、配准的影响。

推荐资料：

- PCL KdTree tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#kdtree
- PCL Octree tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#octree

练习：

- 对每个点找 k 个最近邻，计算平均邻域距离。
- 用不同半径估计法线，观察法线稳定性。

### 3.3 特征与法线

必学内容：

- 法线估计：PCA、邻域尺度、视点一致性。
- 曲率、局部平面性、线性度、散乱度。
- FPFH、SHOT、VFH 等传统描述子。
- 传统特征在配准和识别中的作用。

推荐资料：

- PCL Features tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#features
- Rusu 博士论文《Semantic 3D Object Maps for Everyday Manipulation in Human Living Environments》。

练习：

- 给点云估计法线并可视化。
- 在不同邻域参数下比较法线方向和曲率。
- 计算 FPFH，并用它做粗配准实验。

### 3.4 分割与聚类

必学内容：

- RANSAC 平面分割：地面、墙面、桌面。
- Euclidean Clustering：基于距离的物体聚类。
- Region Growing：基于法线/曲率的区域生长。
- DBSCAN/HDBSCAN：密度聚类。
- 超体素与图分割。

推荐资料：

- PCL Segmentation tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#segmentation
- scikit-learn clustering 文档：https://scikit-learn.org/stable/modules/clustering.html

练习：

- 从道路点云中分割地面。
- 对非地面点做欧式聚类，输出每个聚类的 AABB/OBB。
- 实现一个简单的 3D 障碍物检测 pipeline：ROI -> 降采样 -> 地面分割 -> 聚类 -> 3D 框。

### 3.5 配准与 SLAM 入门

必学内容：

- ICP：point-to-point、point-to-plane。
- NDT：栅格概率模型配准。
- 粗配准：FPFH + RANSAC。
- 多帧融合：pose graph、回环、全局优化。
- LiDAR SLAM 基本流程：特征提取、scan matching、地图维护、回环检测。

推荐资料：

- Open3D registration tutorial：https://www.open3d.org/docs/release/tutorial/pipelines/registration.html
- PCL Registration tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/#registration
- LOAM 论文：《LOAM: Lidar Odometry and Mapping in Real-time》。
- Cartographer 文档：https://google-cartographer.readthedocs.io/

练习：

- 用 ICP 对齐两帧点云。
- 做一个小型点云拼接：多帧点云按位姿变换到同一坐标系。
- 比较 ICP 初值好/坏时的收敛结果。

### 3.6 表面重建与网格

必学内容：

- Poisson Reconstruction。
- Ball Pivoting。
- TSDF/体素融合。
- 点云到 mesh 的质量问题：噪声、洞、法线、密度不均。

推荐资料：

- Open3D surface reconstruction tutorial：https://www.open3d.org/docs/release/tutorial/geometry/surface_reconstruction.html
- MeshLab：https://www.meshlab.net/
- CloudCompare：https://www.cloudcompare.org/

练习：

- 对室内物体点云做法线估计和 Poisson 重建。
- 用 CloudCompare/MeshLab 检查点云质量和网格质量。

## 4. 深度学习点云路线

建议先熟悉传统算法，再进入深度学习。否则模型结构看起来会很热闹，但很难理解为什么要 voxel、pillar、BEV、sparse conv。

### 4.1 深度学习基础

必学内容：

- PyTorch 张量、Dataset/DataLoader、训练循环、loss、optimizer。
- 分类、分割、检测任务的基本形式。
- 评价指标：accuracy、mIoU、AP、mAP、IoU、BEV IoU、3D IoU。
- GPU/CUDA 基础和显存估算。

推荐资料：

- PyTorch tutorials：https://pytorch.org/tutorials/
- Stanford CS231n：https://cs231n.stanford.edu/

练习：

- 用 PyTorch 训练一个 MNIST/CIFAR 小模型，确认训练流程熟练。
- 自己写 Dataset 读取 `.bin` 点云和 label。

### 4.2 点云分类与分割

经典主线：

- PointNet：直接处理无序点集，核心是 permutation invariance。
- PointNet++：引入局部邻域和层次特征。
- DGCNN：动态图和 EdgeConv。
- RandLA-Net：大规模点云语义分割常见 baseline。
- KPConv：点卷积思路，适合理解卷积如何迁移到点集。

推荐论文：

- PointNet：https://arxiv.org/abs/1612.00593
- PointNet++：https://arxiv.org/abs/1706.02413
- DGCNN：https://arxiv.org/abs/1801.07829
- RandLA-Net：https://arxiv.org/abs/1911.11236
- KPConv：https://arxiv.org/abs/1904.08889

推荐代码/框架：

- Open3D-ML：https://github.com/isl-org/Open3D-ML
- PyTorch Geometric：https://pytorch-geometric.readthedocs.io/
- Torch Points3D：https://github.com/torch-points3d/torch-points3d

练习：

- 在 ModelNet40 上跑 PointNet 分类。
- 在 S3DIS 或 SemanticKITTI 小子集上跑语义分割。
- 可视化预测结果：不同类别用不同颜色。

### 4.3 3D 目标检测

核心思路：

- Point-based：直接基于点处理，如 PointRCNN。
- Voxel-based：把点云体素化，如 VoxelNet、SECOND。
- Pillar/BEV：把点云压成 BEV 特征，如 PointPillars。
- Hybrid：点、体素、BEV 融合，如 PV-RCNN。
- Multi-modal：LiDAR + camera 融合。

推荐论文：

- VoxelNet：https://arxiv.org/abs/1711.06396
- SECOND：https://www.mdpi.com/1424-8220/18/10/3337
- PointPillars：https://arxiv.org/abs/1812.05784
- PointRCNN：https://arxiv.org/abs/1812.04244
- PV-RCNN：https://arxiv.org/abs/1912.13192
- CenterPoint：https://arxiv.org/abs/2006.11275

推荐代码/框架：

- OpenPCDet：https://github.com/open-mmlab/OpenPCDet
- MMDetection3D：https://github.com/open-mmlab/mmdetection3d
- NVIDIA MinkowskiEngine：https://github.com/NVIDIA/MinkowskiEngine

练习：

- 用 OpenPCDet 在 KITTI 上跑 demo inference。
- 读懂 KITTI 的 3D box 标注字段。
- 把预测框和点云一起可视化。
- 调整 voxel size / point cloud range，观察速度和精度变化。

### 4.4 多传感器融合

必学内容：

- LiDAR-camera 外参和投影。
- 图像特征采样到点或 BEV。
- Early fusion、middle fusion、late fusion。
- 时间同步、坐标同步、遮挡处理。
- BEVFusion、TransFusion、DeepInteraction 等现代融合思路。

推荐资料：

- nuScenes devkit：https://github.com/nutonomy/nuscenes-devkit
- MMDetection3D fusion models：https://github.com/open-mmlab/mmdetection3d

练习：

- 把 LiDAR 点投影到相机图像。
- 把 3D box 投影到 2D 图像。
- 在 nuScenes mini 上可视化 camera + lidar + annotations。

## 5. 数据集路线

### 5.1 入门数据集

- ModelNet40：CAD 模型点云分类。
- ShapeNet：物体部件分割、形状理解。
- Stanford 3D Indoor Scenes Dataset (S3DIS)：室内语义分割。

适合任务：

- 点云分类。
- part segmentation。
- 室内语义分割。

### 5.2 自动驾驶数据集

- KITTI：https://www.cvlibs.net/datasets/kitti/
- KITTI 3D Object Detection Benchmark：https://www.cvlibs.net/datasets/kitti/eval_object.php?obj_benchmark=3d
- SemanticKITTI：https://semantic-kitti.org/
- nuScenes：https://www.nuscenes.org/
- Waymo Open Dataset：https://waymo.com/open/
- Argoverse 2：https://www.argoverse.org/

适合任务：

- 3D object detection。
- semantic segmentation。
- tracking。
- occupancy / BEV perception。
- sensor fusion。

### 5.3 机器人与室内数据集

- TUM RGB-D：https://cvg.cit.tum.de/data/datasets/rgbd-dataset
- ScanNet：https://www.scan-net.org/
- 3DMatch：http://3dmatch.cs.princeton.edu/

适合任务：

- RGB-D 点云生成。
- 配准。
- 室内重建。
- SLAM 入门。

## 6. 工具链选择

### 6.1 快速实验

首选：

- Python + NumPy + Open3D。
- Jupyter Notebook。
- CloudCompare 做人工检查。

适合：

- 算法验证。
- 可视化。
- 数据清洗。
- 小规模实验。

### 6.2 C++ 工程

首选：

- C++17/20 + CMake + Eigen + PCL。
- Qt/OpenGL 做桌面可视化工具。
- ROS 2 做机器人数据流。

适合：

- 实时处理。
- 桌面标注工具。
- 机器人/自动驾驶系统集成。
- 性能敏感模块。

### 6.3 深度学习工程

首选：

- Python + PyTorch。
- OpenPCDet / MMDetection3D。
- CUDA + sparse convolution。
- TensorBoard / Weights & Biases 记录实验。

适合：

- 3D 检测。
- 语义分割。
- 融合模型。
- benchmark 复现。

## 7. 推荐学习节奏

### 第 1 阶段：1-2 周，建立点云直觉

目标：

- 能加载、显示、保存点云。
- 能解释坐标系、点属性、点云格式。
- 能用 Open3D 做基础处理。

任务：

- 读 Open3D point cloud tutorial。
- 完成 TXT/PLY/PCD 读写转换。
- 做一个点云统计脚本。

产出：

- `point_cloud_viewer.py`
- `convert_txt_to_ply.py`
- 一篇笔记：点云格式和坐标系总结。

### 第 2 阶段：3-5 周，掌握传统算法

目标：

- 能做滤波、降采样、法线估计、地面分割、聚类。
- 理解 KD-Tree、RANSAC、ICP。

任务：

- 跑 PCL/Open3D 的 filtering、segmentation、registration 教程。
- 做道路点云障碍物聚类。
- 做两帧点云 ICP 配准。

产出：

- `ground_segmentation.py`
- `euclidean_clustering.cpp`
- `icp_registration.py`

### 第 3 阶段：6-9 周，进入数据集和 3D 检测

目标：

- 能读 KITTI/nuScenes 格式。
- 能可视化 3D box。
- 能跑一个检测模型 demo。

任务：

- 下载 KITTI object detection 小样本。
- 理解 calibration、label、velodyne 文件。
- 用 OpenPCDet 跑 demo。

产出：

- KITTI 点云 + 3D box 可视化工具。
- 一篇笔记：KITTI 标注字段、坐标系和投影关系。

### 第 4 阶段：10-14 周，深度学习模型复现

目标：

- 理解 PointNet/PointNet++。
- 理解 voxel、pillar、BEV 的检测范式。
- 能训练或微调一个小模型。

任务：

- 跑 PointNet 分类或语义分割。
- 跑 PointPillars/SECOND inference。
- 读一篇检测论文并画出网络结构。

产出：

- 一个可复现实验目录：配置、训练命令、评估结果、可视化图片。
- 一篇笔记：Point-based vs voxel-based vs BEV-based。

### 第 5 阶段：15-24 周，做一个完整作品

任选一个方向：

- 点云标注工具：加载点云、绘制/编辑 3D box、保存 KITTI/COCO-like/自定义 JSON。
- 自动驾驶感知 demo：KITTI 点云 -> 地面分割 -> 聚类 -> 3D 框 -> 可视化。
- 深度学习检测 demo：OpenPCDet 模型 -> 推理 -> 可视化 -> 导出结果。
- 点云配准 demo：多帧点云 -> ICP/NDT -> 融合地图。
- 室内重建 demo：RGB-D -> 点云 -> TSDF/mesh。

推荐作品标准：

- 有 README，说明环境、数据、运行命令。
- 有示例数据或下载说明。
- 有可视化截图/GIF。
- 有清晰的模块划分。
- 能解释每个核心参数为什么这么设。

## 8. 经典论文阅读顺序

建议按问题读，不要按年份硬读。

### 点云直接学习

1. PointNet
2. PointNet++
3. DGCNN
4. KPConv
5. RandLA-Net

### 3D 检测

1. VoxelNet
2. SECOND
3. PointPillars
4. PointRCNN
5. PV-RCNN
6. CenterPoint

### 配准与 SLAM

1. ICP 原始思想和 point-to-plane ICP。
2. NDT。
3. LOAM。
4. LeGO-LOAM。
5. LIO-SAM。

阅读方法：

- 第一遍只看：问题定义、输入输出、整体 pipeline、实验数据集。
- 第二遍看：关键模块、loss、坐标变换、后处理。
- 第三遍再看：消融实验、失败案例、工程限制。

## 9. 实战项目清单

### 入门项目

- 点云格式转换器：TXT/CSV/PLY/PCD/BIN。
- 点云查看器：旋转、平移、缩放、按高度/强度着色。
- 点云裁剪工具：手动设置 ROI 并导出。

### 算法项目

- 地面分割：RANSAC plane / Progressive Morphological Filter。
- 障碍物聚类：VoxelGrid + ground removal + Euclidean clustering。
- 点云配准：FPFH + RANSAC + ICP。
- 点云重建：RGB-D -> 点云 -> mesh。

### 深度学习项目

- ModelNet40 分类。
- SemanticKITTI 小规模语义分割。
- KITTI 3D detection inference。
- 3D box 可视化和误差分析。

### 工程项目

- Qt/C++ 点云标注工具。
- ROS 2 点云订阅、过滤、发布节点。
- Web 点云查看器：Three.js + Potree。
- 自动驾驶数据集浏览器：图像、点云、标定、3D 框同步显示。

## 10. 常见坑

- 只看模型不看数据：点云领域很多问题来自坐标系、标定、时间同步和数据格式。
- 只跑 demo 不做可视化：没有可视化，很难发现 3D box 方向、坐标轴和单位错误。
- 忽略单位：毫米、厘米、米混用会让算法表现完全异常。
- 忽略坐标系定义：camera 坐标、LiDAR 坐标、vehicle 坐标的轴方向经常不同。
- 盲目调参：voxel size、ROI、聚类半径、score threshold 都和传感器密度强相关。
- 过早追 SOTA：先复现一个可靠 baseline，比收藏十篇新论文更有价值。

## 11. 推荐资料总表

### 文档与库

- Open3D：https://www.open3d.org/docs/
- PCL tutorials：https://pcl.readthedocs.io/projects/tutorials/en/latest/
- CloudCompare：https://www.cloudcompare.org/
- MeshLab：https://www.meshlab.net/
- ROS 2 docs：https://docs.ros.org/
- Ceres Solver：https://ceres-solver.org/
- Eigen：https://eigen.tuxfamily.org/dox/

### 深度学习框架

- PyTorch：https://pytorch.org/tutorials/
- Open3D-ML：https://github.com/isl-org/Open3D-ML
- OpenPCDet：https://github.com/open-mmlab/OpenPCDet
- MMDetection3D：https://github.com/open-mmlab/mmdetection3d
- MinkowskiEngine：https://github.com/NVIDIA/MinkowskiEngine
- PyTorch3D tutorials：https://pytorch3d.org/tutorials/

### 数据集

- KITTI：https://www.cvlibs.net/datasets/kitti/
- SemanticKITTI：https://semantic-kitti.org/
- nuScenes：https://www.nuscenes.org/
- Waymo Open Dataset：https://waymo.com/open/
- Argoverse 2：https://www.argoverse.org/
- ModelNet：https://modelnet.cs.princeton.edu/
- ShapeNet：https://shapenet.org/
- ScanNet：https://www.scan-net.org/
- TUM RGB-D：https://cvg.cit.tum.de/data/datasets/rgbd-dataset

### 课程和补充材料

- Stanford CS231n：https://cs231n.stanford.edu/
- 3Blue1Brown Linear Algebra：https://www.3blue1brown.com/topics/linear-algebra
- SLAM Book《视觉 SLAM 十四讲》：适合补坐标变换、优化和 SLAM 思路。
- Probabilistic Robotics：适合机器人定位、地图和概率基础。

## 12. 最小可行学习路径

如果时间有限，只走这条主线：

1. NumPy + Open3D：读写、可视化、滤波、降采样。
2. 坐标系与刚体变换：4x4 矩阵、外参、投影。
3. RANSAC 地面分割 + 欧式聚类。
4. ICP 配准。
5. KITTI 数据格式和 3D box 可视化。
6. OpenPCDet 跑 PointPillars demo。
7. 做一个完整小项目并写 README。

这条线学完，你已经能进入大多数点云工程或 3D 感知项目的代码，不会只停留在“看过论文但跑不通”的阶段。
