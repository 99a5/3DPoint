# PointCloudLabelDemo

一个用于学习 3D 点云标注流程的 Qt/C++ demo。它不依赖 PCL，适合先理解点云可视化、3D 框标注、属性编辑和 JSON 保存加载。

## 功能

- 生成示例道路点云，也可以加载简单文本点云。
- 支持鼠标左键旋转、右键或中键平移、滚轮缩放。
- 支持新增、选择、删除 3D 标注框。
- 支持编辑标注类别、中心点、尺寸和航向角。
- 支持保存/加载 JSON 标注文件。

## 点云格式

支持普通文本文件，每行至少包含：

```text
x y z
```

也可以包含颜色：

```text
x y z r g b
```

其中颜色范围可以是 `0-255` 或 `0-1`。

## 构建

```powershell
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_PREFIX_PATH=D:\Qt\Qt5.12.8\5.12.8\msvc2017_64
cmake --build build
.\build\PointCloudLabelDemo.exe
```

如果你使用 Visual Studio 生成器，可以把第一条命令换成：

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH=D:\Qt\Qt5.12.8\5.12.8\msvc2017_64
```
