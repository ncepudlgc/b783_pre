# Matrix Operations Library

## Repo简介

这是一个用 C 语言实现的矩阵运算库项目，提供了多种矩阵运算功能，包括矩阵加法、减法、乘法、转置以及使用高斯消元法求解线性方程组。

### 主要功能

- **矩阵加法（+）**：将两个相同维度的矩阵相加
- **矩阵减法（-）**：从矩阵 A 中减去矩阵 B
- **矩阵乘法（*）**：计算两个矩阵的乘积
- **矩阵转置（T）**：转置矩阵 A
- **线性方程组求解（s）**：使用高斯消元法求解 Ax=B

### 技术栈

- **编程语言**：C
- **构建工具**：Makefile
- **主要库**：标准 C 库（stdio.h, stdlib.h, math.h）

### 项目结构

```
b783_pre/
├── myAO.c          # 矩阵运算核心实现
├── myAO.h          # 矩阵运算函数声明
├── utility.c       # 工具函数实现（随机填充、打印矩阵）
├── utility.h       # 工具函数声明
├── Makefile        # 构建配置
├── README.md       # 使用说明
└── test.c          # 测试程序（待创建）
```

### 核心函数

**矩阵内存管理**：
- `allocateMatrix(int rows, int cols)` - 分配矩阵内存
- `freeMatrix(double **matrix, int rows)` - 释放矩阵内存

**矩阵运算**：
- `addMatrices()` - 矩阵加法
- `subtractMatrices()` - 矩阵减法
- `multiplicationMatrices()` - 矩阵乘法
- `transposeMatrices()` - 矩阵转置
- `SolveAxB()` - 求解线性方程组

**工具函数**：
- `fillRandom()` - 随机填充矩阵
- `printMatrix()` - 打印矩阵

### 使用方式

编译项目：
```bash
make
```

运行程序：
```bash
./myAO print_flag operation nA mA nB mB
```

参数说明：
- `print_flag`: 控制是否打印初始矩阵和结果矩阵（0 或 1）
- `operation`: 要执行的矩阵运算（+, -, *, T, s）
- `nA, mA`: 矩阵 A 的行数和列数
- `nB, mB`: 矩阵 B 的行数和列数（转置操作不需要）

## 题目Prompt

Create a 'test.c' file that contains a main function that uses the args from main(int argc, char **argv) to call the functions from 'myAO.c' to preform matrix operations on random matrices of given sizes, as specified in the 'README.md' file. The results of the operations should be printed to the command line depending on the args values. Assume the Header files already exist.

## PR链接

https://github.com/ncepudlgc/b783_pre/pull/1
