# OpenGL 并行加速计算示例

本项目演示如何在 Windows、Linux 及 ARM 平台下，使用 OpenGL Compute Shader 实现矩阵乘法的并行加速，并对比 GPU 与 CPU 的计算性能。

## 特性
- 使用 CMake 构建，跨平台支持 MSVC、Clang、GCC
- GLFW 创建 OpenGL 上下文，GLAD 加载 OpenGL API
- 利用 OpenGL 4.3+ Compute Shader 实现大规模矩阵乘法
- 自动统计并输出 GPU 与 CPU 计算耗时
- 支持命令行运行，无需窗口显示

## 依赖
- [GLFW](https://www.glfw.org/)（已集成于 deps/）
- [GLAD](https://glad.dav1d.de/)（已集成于 deps/）
- CMake 3.16+
- Visual Studio 2022/MSVC 或 GCC/Clang

## 目录结构
```
GLexample/
├── src/           # 源码，包括 main.cpp 和 glad.c
├── include/       # 头文件
├── deps/          # 第三方库（GLFW/GLAD）
├── CMakeLists.txt # 构建脚本
├── README.md      # 项目说明
```

## 构建与运行（Windows x86/x64/ARM）
1. 打开 MSVC 开发者命令行或确保 MSVC 在 PATH 中。
2. 执行如下命令：
   ```
   mkdir build
   cd build
   cmake -G "Visual Studio 17 2022" ..
   cmake --build . --config Release
   ```
3. 运行生成的可执行文件：
   ```
   .\bin\GLexample.exe
   ```

## 构建与运行（Linux x86/x64/ARM）
1. 安装 CMake、GCC 或 Clang、OpenGL 驱动。
2. 执行如下命令：
   ```
   mkdir build
   cd build
   cmake ..
   make -j
   ```
3. 运行生成的可执行文件：
   ```
   ./bin/GLexample
   ```

### Linux 依赖说明
- 需安装 OpenGL 驱动（如 Mesa）、GLFW、GLAD（可用系统包或源码编译）。
- 推荐使用 GCC 或 Clang。
- 若在 ARM Linux 上运行，需确保硬件和驱动支持 OpenGL Compute Shader。

## ARM 平台支持
本项目可在 Windows ARM 设备（如 Surface Pro X）或 Linux ARM64 平台上编译运行。

### ARM 构建方法
1. 安装支持 ARM 的工具链（如 Visual Studio ARM64 工具集，或 GCC/Clang for ARM）。
2. Windows 下使用 CMake 指定 ARM 架构生成器，例如：
   ```
   cmake -G "Visual Studio 17 2022" -A ARM64 ..
   cmake --build . --config Release
   ```
3. Linux 下直接用 GCC/Clang 交叉编译或原生编译。
4. 确保 deps/ 下的 GLFW/GLAD 库为 ARM 版本（可自行编译或下载官方 ARM 预编译包）。
5. 运行生成的 ARM 可执行文件。

### ARM 依赖说明
- 需确保 OpenGL 驱动和硬件支持 Compute Shader（部分 ARM GPU 可能不支持或需更换为 OpenGL ES）。
- GLFW/GLAD 需为 ARM 架构编译。
- 推荐使用 Clang 或 GCC/Visual Studio ARM64 工具链。

## 示例输出
程序将自动输出 GPU 和 CPU 的矩阵乘法结果及耗时对比。

## 适用场景
- OpenGL 并行计算入门
- GPU/CPU 性能对比
- Compute Shader 实践

---
如需自定义矩阵大小或算法，请修改 `src/main.cpp`。
