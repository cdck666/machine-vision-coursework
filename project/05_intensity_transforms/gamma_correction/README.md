# Gamma 矫正

机器视觉技术与应用 · 编程练习 08 · 灰度变换与增强

对应《11周课堂》练习 1。将每个 8 位通道值归一化为 `x = I / 255`，计算 `y = x^gamma`，再乘以 255 并取整。分别实现逐像素直接计算与 256 项查找表，再比较两张结果。

实测使用单独提供的暗图作为演示输入，默认 `gamma = 0.45`。两种实现的最大通道差值为 **0**。验证 `gamma = 1` 时，输出与输入逐像素一致。

| 原图 | 矫正结果（直接法与查表法一致） |
| --- | --- |
| ![原图](assets/input.png) | ![Gamma 矫正结果](docs/gamma_corrected.png) |

## 运行

在 VS Code 单独打开 `gamma_correction` 工程文件夹，按 **F5**，选择 **运行Gamma 矫正 (MSVC)**。主程序在 `src/main.cpp`。程序显示原图和处理结果，按任意键退出。输出为 `results/gamma_direct.png` 和 `results/gamma_lut.png`。

沿用课程的 MSVC Build Tools 和 OpenCV 4.12.0。将 `OPENCV_ROOT` 指向 OpenCV 构建目录，在工程目录执行 `build.cmd` 后，也可运行 `build\gamma_correction.exe --gamma 0.45 --no-gui` 只保存结果。当前终端需能找到 OpenCV DLL。
