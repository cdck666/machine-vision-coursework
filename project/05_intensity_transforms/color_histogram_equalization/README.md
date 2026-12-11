# 三通道直方图均衡

机器视觉技术与应用 · 编程练习 09 · 灰度变换与增强

对应《11周课堂》练习 2。用 `cv::split` 分离 B、G、R 通道，分别调用单通道 `cv::equalizeHist`，再用 `cv::merge` 合成彩色结果。

用单独提供的 562 × 315 像素原图验证，输出保持相同尺寸和三个通道。各通道单独均衡会改变通道间的相对比例，暗部对比度提高的同时也会放大色斑和压缩痕迹。

| 原图 | BGR 逐通道均衡 |
| --- | --- |
| ![原图](assets/input.png) | ![三通道均衡结果](docs/equalized_bgr.png) |

## 运行

在 VS Code 单独打开 `color_histogram_equalization` 工程文件夹，按 **F5**，选择 **运行三通道直方图均衡 (MSVC)**。主程序在 `src/main.cpp`。程序显示原图和处理结果，按任意键退出。输出为 `results/equalized_bgr.png`。

沿用课程的 MSVC Build Tools 和 OpenCV 4.12.0。将 `OPENCV_ROOT` 指向 OpenCV 构建目录，在工程目录执行 `build.cmd` 后，也可运行 `build\color_histogram_equalization.exe --no-gui` 只保存结果。当前终端需能找到 OpenCV DLL。
