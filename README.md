# GraphicEngine
## 此项目是基于 C++ (C++17) 和 Qt 框架开发的 2D 图形绘制引擎。该项目构建了一个自定义的绘图系统，实现了从基础图元绘制到复杂图形变换、裁剪和填充的一系列计算机图形学功能。
![项目截图](UI.png)

**📖 项目简介**

该项目采用 **MVC (Model-View-Controller)** 风格的架构设计：

- **View (CanvasWidget)**: 负责屏幕显示和捕获用户交互。
- **Controller (Tools)**: 不同的工具（如画线、选择）处理具体的鼠标逻辑。
- **Model/Engine (DrawEngine & Shapes)**: 负责核心的像素级渲染算法和图元数据管理。

主要用于演示或学习计算机图形学算法的实现（如光栅化、裁剪算法等）。

**✨ 功能特性**

**1\. 基础图元绘制**

支持多种基本几何图形的交互式绘制：

- **直线** (LineTool)：支持自定义线宽、线型和线帽。
- **圆弧** (ArcTool)：交互式绘制圆弧。
- **多边形** (PolygonTool)：支持多边形绘制。
- **贝塞尔曲线** (BezierTool)：绘制平滑曲线。

**2\. 图形操作与编辑**

- **选择模式** (SelectTool)：选中已有图元进行操作。
- **几何变换**：支持对图形进行平移、旋转和缩放。
    - 支持设置变换参考点（图形质心或自定义点）。
- **裁剪** (ClipTool)：实现图形裁剪功能。
- **填充** (FillTool)：支持区域填充算法（光栅化填充）。

**3\. 样式与属性**

在 UI 工具栏中支持实时调整：

- 线宽 (Pen Width)
- 线型 (Line Style)
- 线帽样式 (Line Cap)

**🛠️ 技术栈**

- **编程语言**: C++17
- **GUI 框架**: Qt 6 (兼容 Qt 5)
    - 组件: Widgets, LinguistTools
- **构建工具**: CMake (最低版本 3.16)

## 项目结构

源码位于仓库根目录。

| 文件 | 职责 |
| --- | --- |
| `main.cpp`、`mainwindow.*` | 程序入口、工具栏和变换面板 |
| `canvaswidget.*` | 转发鼠标事件，在交互、工具切换及窗口变化时按需重绘 |
| `drawengine.*` | 管理画布和图元，执行光栅化、裁剪与扫描线填充 |
| `shape.h`、`*shape.*` | 图元接口及实现，光栅填充按行保存连续区间 |
| `basetool.h`、`*tool.*` | 绘制、选择、裁剪和填充工具 |
| `tests/canvas_tests.cpp` | 检查填充结果、尺寸变化、空闲和交互重绘 |

## 编译、测试与运行

需要 CMake 3.16 或更高版本、C++17 编译器和 Qt（Widgets、LinguistTools）。
已在 Windows、Qt 6.8.0、MinGW 13.1 下验证。使用 Qt Creator 时，打开根目录的
`CMakeLists.txt` 并选择与 Qt 匹配的桌面套件。移动工程后请使用新的构建目录。

也可以在已配置 Qt 和编译器的终端中运行以下命令。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
cd build
ctest -C Release --output-on-failure
```

如果 CMake 找不到 Qt，请在第一条命令后追加 `-DCMAKE_PREFIX_PATH="D:/Qt/6.8.0/mingw_64"`，并换成实际安装目录。
在 Windows 的 MinGW 环境中运行 `GraphicEngine.exe`，多配置生成器的可执行文件通常位于 `Release/`。
仅构建应用时可在配置阶段指定 `-DBUILD_TESTING=OFF`。
