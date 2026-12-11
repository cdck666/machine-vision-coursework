# Gamma 暗图文字增强

机器视觉技术与应用 · 编程练习 10 · 灰度变换与增强

对应《11周课堂》练习 3。输入是课件中嵌入的 1281 × 720 像素暗图。对 B、G、R 通道应用相同的 Gamma 查找表，默认取 `gamma = 0.22`，从画面右侧读出 **「李竹老师超级帅」**。

放大图取自增强结果中本题文字所在区域。程序对整幅图做 Gamma 矫正，文字由人眼辨读。

| 原图 | Gamma 增强 |
| --- | --- |
| ![课件暗图](assets/hidden_text.jpg) | ![增强结果](docs/enhanced_text.png) |

![文字区域放大图](docs/text_detail.png)

## 运行

在 VS Code 单独打开 `hidden_text_gamma` 工程文件夹，按 **F5**，选择 **运行Gamma 暗图文字增强 (MSVC)**。主程序在 `src/main.cpp`。程序显示原图和处理结果，按任意键退出。输出为 `results/enhanced_text.png` 和 `results/text_detail.png`。

沿用课程的 MSVC Build Tools 和 OpenCV 4.12.0。将 `OPENCV_ROOT` 指向 OpenCV 构建目录，在工程目录执行 `build.cmd` 后，也可运行 `build\hidden_text_gamma.exe --gamma 0.22 --no-gui` 只保存结果。当前终端需能找到 OpenCV DLL。
