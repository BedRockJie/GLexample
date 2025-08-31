#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>

// Shader 源码
const char* computeShaderSource = R"(
#version 430 core
layout (local_size_x = 16, local_size_y = 16, local_size_z = 1) in;
layout (push_constant) uniform Dimensions { int M; int K; int N; } dims;
layout(std430, binding = 0) readonly buffer MatrixA { float A[]; };
layout(std430, binding = 1) readonly buffer MatrixB { float B[]; };
layout(std430, binding = 2) writeonly buffer MatrixC { float C[]; };
void main() {
    ivec2 storePos = ivec2(gl_GlobalInvocationID.xy);
    if (storePos.x >= dims.N || storePos.y >= dims.M) return;
    float sum = 0.0;
    for (int i = 0; i < dims.K; ++i) {
        sum += A[storePos.y * dims.K + i] * B[i * dims.N + storePos.x];
    }
    C[storePos.y * dims.N + storePos.x] = sum;
}
)";

int main() {
    // 1. 初始化 GLFW 和 GLAD
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE); // 创建一个不可见的窗口

    GLFWwindow* window = glfwCreateWindow(1, 1, "Compute", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // 2. 编译 Compute Shader
    GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);
    glShaderSource(computeShader, 1, &computeShaderSource, NULL);
    glCompileShader(computeShader);
    // ... (省略了错误检查)

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, computeShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(computeShader);

    // 3. 准备数据
    int M = 512, K = 1024, N = 512;
    std::vector<float> h_A(M * K, 1.0f); // 初始化为1
    std::vector<float> h_B(K * N, 2.0f); // 初始化为2
    std::vector<float> h_C(M * N);

    // 4. 创建 GPU 缓冲区 (SSBO)
    GLuint ssboA, ssboB, ssboC;
    glGenBuffers(1, &ssboA);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboA);
    glBufferData(GL_SHADER_STORAGE_BUFFER, h_A.size() * sizeof(float), h_A.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &ssboB);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboB);
    glBufferData(GL_SHADER_STORAGE_BUFFER, h_B.size() * sizeof(float), h_B.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &ssboC);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboC);
    glBufferData(GL_SHADER_STORAGE_BUFFER, h_C.size() * sizeof(float), NULL, GL_STATIC_READ);

    // 5. 运行计算任务并计时
    auto gpu_start = std::chrono::high_resolution_clock::now();
    glUseProgram(shaderProgram);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssboA);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, ssboB);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, ssboC);
    glUniform3i(glGetUniformLocation(shaderProgram, "dims"), M, K, N);
    GLuint numGroupsX = (N + 15) / 16; // 向上取整
    GLuint numGroupsY = (M + 15) / 16;
    glDispatchCompute(numGroupsX, numGroupsY, 1);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboC);
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, h_C.size() * sizeof(float), h_C.data());
    auto gpu_end = std::chrono::high_resolution_clock::now();
    double gpu_time = std::chrono::duration<double, std::milli>(gpu_end - gpu_start).count();

    // 6. 从 GPU 读回结果
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboC);
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, h_C.size() * sizeof(float), h_C.data());
    
    // 7. 验证结果
    std::cout << "GPU computation finished. Verifying result..." << std::endl;
    bool success = true;
    for(int i = 0; i < 5; ++i) { // 检查前5个元素
        if (h_C[i] != (float)K * 2.0f) {
            success = false;
            std::cout << "Mismatch at index " << i << "! Got " << h_C[i] << ", expected " << (float)K * 2.0f << std::endl;
        }
    }
    if(success) {
        std::cout << "Result is correct!" << std::endl;
        std::cout << "C[0] = " << h_C[0] << std::endl;
    }
    
    // CPU 计算并计时
    std::vector<float> cpu_C(M * N, 0.0f);
    auto cpu_start = std::chrono::high_resolution_clock::now();
    for (int row = 0; row < M; ++row) {
        for (int col = 0; col < N; ++col) {
            float sum = 0.0f;
            for (int i = 0; i < K; ++i) {
                sum += h_A[row * K + i] * h_B[i * N + col];
            }
            cpu_C[row * N + col] = sum;
        }
    }
    auto cpu_end = std::chrono::high_resolution_clock::now();
    double cpu_time = std::chrono::duration<double, std::milli>(cpu_end - cpu_start).count();

    std::cout << "CPU computation finished. Verifying result..." << std::endl;
    bool cpu_success = true;
    for(int i = 0; i < 5; ++i) {
        if (cpu_C[i] != (float)K * 2.0f) {
            cpu_success = false;
            std::cout << "CPU Mismatch at index " << i << "! Got " << cpu_C[i] << ", expected " << (float)K * 2.0f << std::endl;
        }
    }
    if(cpu_success) {
        std::cout << "CPU Result is correct!" << std::endl;
        std::cout << "CPU C[0] = " << cpu_C[0] << std::endl;
    }

    // 9. 输出计时
    std::cout << "GPU time: " << gpu_time << " ms" << std::endl;
    std::cout << "CPU time: " << cpu_time << " ms" << std::endl;

    // 8. 清理
    glDeleteBuffers(1, &ssboA);
    glDeleteBuffers(1, &ssboB);
    glDeleteBuffers(1, &ssboC);
    glDeleteProgram(shaderProgram);
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}