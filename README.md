<div align="center">

# MultiSolvers

### 三平台数学库与求解器测试用例集

**ARM · 申威 Sunway · 海光 Hygon**

数学库 / 求解器自适应适配研究 · 核心计算测试 · 平台间源码对照

![Platforms](https://img.shields.io/badge/platforms-3-2563eb?style=flat-square)
![Libraries](https://img.shields.io/badge/libraries-22-0d9488?style=flat-square)
![Benchmarks](https://img.shields.io/badge/benchmark.c-66-7c3aed?style=flat-square)
![Helpers](https://img.shields.io/badge/helper_headers-9-475569?style=flat-square)

[仓库概览](#overview) · [库与测试函数](#benchmarks) · [配置说明](#configuration) · [使用方法](#usage) · [计时与校验](#results)

</div>

---

<a id="overview"></a>
## 仓库概览

本仓库按 ARM（`arm`）、申威（`sw`）和海光（`hg`）三个平台，收录数学库 / 求解器自适应适配相关的测试入口源码，用于在配套环境中复现和扩展测试。

| 内容 | 数量 | 说明 |
| :--- | :---: | :--- |
| 平台 | **3** | [arm](arm/) · [sw](sw/) · [hg](hg/) |
| 每平台用例 | **22** | 每个用例目录中有一个 `benchmark.c` |
| 测试入口 | **66** | 保留各平台源码内容与用例目录名称 |
| 辅助头文件 | **9** | 每个平台各有 1 个 `core-timing.h`、2 个 `bench_common.h` |

> [!NOTE]
> 本仓库包含测试入口和少量计时、校验辅助文件。第三方库及其头文件、C++ 包装函数实现、构建脚本、输入数据和测试结果不在收录范围内。编译运行需要原项目的配套环境。

### 目录结构

```text
MultiSolvers/
├── README.md
├── arm/                           # ARM：22 个用例 + 1 个辅助目录
│   ├── build-support/
│   │   └── core-timing.h          # 多个用例共用的计时工具
│   ├── armadillo/
│   │   └── benchmark.c
│   ├── libfixmath/
│   │   ├── benchmark.c
│   │   └── bench_common.h        # 当前用例的计时与校验工具
│   ├── wavelib/
│   │   ├── benchmark.c
│   │   └── bench_common.h
│   └── ...                       # 其他用例见下方索引
├── sw/                            # 申威：相同的用例与辅助文件布局
│   └── ...
└── hg/                            # 海光：相同的用例与辅助文件布局
    ├── armadillo-9.500.x/         # Armadillo 的目录名与另两平台不同
    │   └── benchmark.c
    └── ...
```

`build-support` 是辅助目录，不计入 22 个用例。下方每个库均提供三平台的源码链接。

<a id="benchmarks"></a>
## 库与测试函数

### 分类索引

| 方向 | 库与用例 |
| :--- | :--- |
| 矩阵运算与数值内核 | [Armadillo](#armadillo) · [Blaze](#blaze) · [Eigen](#eigen) · [Ginkgo](#ginkgo) · [SuiteSparse](#suitesparse) |
| 优化与自动微分 | [Ceres Solver](#ceres) · [CppAD](#cppad) · [HiGHS](#highs) · [Ipopt](#ipopt) · [OSQP](#osqp) |
| 科学计算与方程求解 | [hypre](#hypre) · [MFEM](#mfem) · [MUMPS](#mumps) · [PETSc](#petsc) · [SLEPc](#slepc) · [SUNDIALS](#sundials) · [SuperLU](#superlu) |
| 网格与图处理 | [METIS](#metis) · [Scotch](#scotch) |
| 信号处理与定点计算 | [KissFFT](#kissfft) · [libfixmath](#libfixmath) · [wavelib](#wavelib) |

**阅读约定：**“库的作用”介绍项目的一般用途；“测试调用”说明此处入口实际覆盖的计算。通过 `library_call`、`blaze_kernel`、`solve_problem` 或 `run_problem` 调用的库函数，已结合原项目的包装源码及构建选择核对；这些包装源码本身未收录。编译宏控制的其他路径会明确标注，不表示一次执行覆盖所有路径。

### 01 · 矩阵运算与数值内核

<a id="armadillo"></a>
<details open>
<summary><strong>Armadillo — 矩阵计算与二维卷积</strong></summary>

- **库的作用：**C++ 线性代数库，提供矩阵、向量、分解、统计及信号处理运算，适合用接近数学表达式的方式编写数值计算程序。
- **测试调用：**`benchmark.c → library_call(input) → arma::conv2(data, filter)`；原项目选择 `conv2.cpp`。
- **计算内容：**对 `1024 × 1024` 数据矩阵与 `31 × 31` 卷积核执行二维卷积；入口初始化输入并打印输出矩阵中一个采样值。对应构建配置提供 `INPUT_SIZE=1049537`。
- **结果含义：**采样值用于观察输出，不是完整卷积结果的误差校验。

源码：[ARM](arm/armadillo/benchmark.c) · [SW](sw/armadillo/benchmark.c) · [HG](hg/armadillo-9.500.x/benchmark.c)

</details>

<a id="blaze"></a>
<details>
<summary><strong>Blaze — 稠密矩阵与转置乘法</strong></summary>

- **库的作用：**高性能 C++ 数学库，利用表达式模板组织稠密、稀疏矩阵和向量运算。
- **测试调用：**`benchmark.c → blaze_kernel(...) → first * blaze::trans(second)`；包装层用 `blaze::CustomMatrix` 映射现有数组。
- **计算内容：**对 `192 × 192` 矩阵反复计算 `C = A × Bᵀ`，计时范围围绕调用循环。
- **结果含义：**打印结果矩阵的三个采样元素，当前入口没有完整参考矩阵校验。

源码：[ARM](arm/blaze-master/benchmark.c) · [SW](sw/blaze-master/benchmark.c) · [HG](hg/blaze-master/benchmark.c)

</details>

<a id="eigen"></a>
<details>
<summary><strong>Eigen — 矩阵分解与线性系统求解</strong></summary>

- **库的作用：**C++ 模板线性代数库，提供矩阵和向量运算、分解、特征值计算以及线性系统求解。
- **测试调用：**`benchmark.c → solve_problem(...)`。包装层按 `DEFAULT_CASE` 选择 `Eigen::JacobiSVD` 与 `.solve()`（1）、`Eigen::HouseholderQR` 与 `.solve()`（2），或 `Eigen::SelfAdjointEigenSolver` 及其 `eigenvectors()`、`eigenvalues()`（其他值）。
- **计算内容：**构造对称矩阵，以矩阵各行之和作为右端项，因此已知解为全 1 向量；调用分解 / 求解，再检查最大绝对误差 `< 1e-8`。
- **配置差异：**核对到的原项目包装层选择为 `3`，即自伴矩阵特征分解；本仓库 ARM、SW 的入口却在文件内固定 `DEFAULT_CASE=1`，影响入口矩阵规模与打印值。两者是独立编译单元，不能仅凭入口打印的 case 推断包装层算法。详见[配置说明](#configuration)。

源码：[ARM](arm/eigen-master/benchmark.c) · [SW](sw/eigen-master/benchmark.c) · [HG](hg/eigen-master/benchmark.c)

</details>

<a id="ginkgo"></a>
<details>
<summary><strong>Ginkgo — 块 Jacobi 预条件器</strong></summary>

- **库的作用：**面向多种硬件后端的数值线性代数库，提供稀疏矩阵、迭代求解器和预条件器。
- **测试调用：**`benchmark.c → run_problem()`；核对到的 `DEFAULT_CASE=2` 路径使用 `gko::ReferenceExecutor::create()`，通过 `gko::preconditioner::Jacobi<double, int>::build()` 创建工厂，再调用 `generate()` 和 `apply()`。
- **计算内容：**构造 8192 个 `32 × 32` 块组成的块对角矩阵，生成并应用块 Jacobi 预条件器，检查输出与全 1 向量的误差；入口要求返回值有限且 `< 1e-8`。
- **其他路径：**包装层 case 1 为 `gko::matrix::Fft::create()` / `apply()`；其他 case 为稠密矩阵 `Dense::apply()`。当前核对的用例使用 ReferenceExecutor，不能据此宣称测量了 GPU 后端。

源码：[ARM](arm/ginkgo-develop/benchmark.c) · [SW](sw/ginkgo-develop/benchmark.c) · [HG](hg/ginkgo-develop/benchmark.c)

</details>

<a id="suitesparse"></a>
<details>
<summary><strong>SuiteSparse — 稀疏列散射累加</strong></summary>

- **库的作用：**稀疏矩阵算法套件，涵盖稀疏直接求解、排序、分解和图相关计算；此用例使用其中的 CSparse 组件。
- **测试调用：**`cs_spalloc()` 分配稀疏列和模式存储，核心循环调用 `cs_scatter()`，最后通过 `cs_spfree()` 释放对象。
- **计算内容：**构造 1024 行、512 个非零元的稀疏列，将缩放后的列值散射累加到工作向量，并维护非零模式。
- **结果含义：**输出模式项数与采样值。本用例测量散射累加内核，不执行完整稀疏分解。

源码：[ARM](arm/SuiteSparse-stable/benchmark.c) · [SW](sw/SuiteSparse-stable/benchmark.c) · [HG](hg/SuiteSparse-stable/benchmark.c)

</details>

### 02 · 优化与自动微分

<a id="ceres"></a>
<details>
<summary><strong>Ceres Solver — Jet 自动微分幂运算</strong></summary>

- **库的作用：**非线性最小二乘与优化库，常用于曲线拟合、参数估计和计算机视觉中的优化问题，支持自动微分。
- **测试调用：**`benchmark.c → library_call(...) → ceres::pow(first, second)`；包装源码中的 `MATH_FUNCTION` 宏由原构建配置设为 `pow`。
- **计算内容：**使用 `ceres::Jet<double, 32>`，每个输入包含 1 个函数值与 32 个导数分量，对 4096 组数据重复执行幂运算，打印两个采样值。
- **测试范围：**覆盖 Jet 的数值及导数传播，不调用完整的 `ceres::Solve()` 优化流程。

源码：[ARM](arm/ceres-solver-master/benchmark.c) · [SW](sw/ceres-solver-master/benchmark.c) · [HG](hg/ceres-solver-master/benchmark.c)

</details>

<a id="cppad"></a>
<details>
<summary><strong>CppAD — Runge–Kutta 数值积分</strong></summary>

- **库的作用：**C++ 自动微分库，支持记录计算过程、计算导数与 Jacobian，同时提供若干数值算法工具。
- **测试调用：**核对到的 `runge` 配置为 `TARGET_KIND=1`：`library_call(...) → CppAD::Runge45(...)`；包装层通过 `Equation::Ode()` 回调入口中的 `ode_rhs()`。
- **计算内容：**对 1024 个状态分量的 `dy/dt = y(1-y)` 方程，从 `t=0` 积分到 `t=1`，每次调用使用 256 步，入口重复调用 16 次并打印采样结果。
- **其他路径：**`TARGET_KIND=2` 对应 `CppAD::LuSolve()`；`TARGET_KIND=3` 对应 `CppAD::ADFun<double>::Jacobian()`，并需配套 `library_create()` / `library_destroy()`。这些路径要求不同包装实现，不能只切换入口宏就完成运行。

源码：[ARM](arm/CppAD-main/benchmark.c) · [SW](sw/CppAD-main/benchmark.c) · [HG](hg/CppAD-main/benchmark.c)

</details>

<a id="highs"></a>
<details>
<summary><strong>HiGHS — 基矩阵分解</strong></summary>

- **库的作用：**线性规划、混合整数规划和二次规划求解器，包含单纯形法等优化算法及其线性代数基础模块。
- **测试调用：**`benchmark.c → library_call() → HFactor::setup() → HFactor::build()`；核心计时针对 `build()`。
- **计算内容：**包装层构造一个 1200 阶矩阵及基变量索引，执行基矩阵分解，并将返回的秩亏信息传回入口打印。
- **测试范围：**测试 HiGHS 内部的基矩阵分解模块，不是完整规划问题的 `Highs::run()` 求解。

源码：[ARM](arm/HiGHS-master/benchmark.c) · [SW](sw/HiGHS-master/benchmark.c) · [HG](hg/HiGHS-master/benchmark.c)

</details>

<a id="ipopt"></a>
<details>
<summary><strong>Ipopt — 边界步长计算</strong></summary>

- **库的作用：**大规模连续非线性优化求解器，使用内点方法处理带约束的非线性优化问题。
- **测试调用：**`benchmark.c → library_call() → Ipopt::DenseVector::FracToBound()`；包装层通过 `DenseVectorSpace::MakeNewDenseVector()` 创建数值向量与方向向量。
- **计算内容：**对长度为 262144 的向量执行 512 次 fraction-to-boundary 步长查询，改变边界比例参数并累计返回值。
- **测试范围：**测试内点法中的边界步长辅助运算，不执行完整非线性优化迭代；入口打印累计结果。

源码：[ARM](arm/Ipopt-stable-3.14/benchmark.c) · [SW](sw/Ipopt-stable-3.14/benchmark.c) · [HG](hg/Ipopt-stable-3.14/benchmark.c)

</details>

<a id="osqp"></a>
<details>
<summary><strong>OSQP — 带约束二次规划求解</strong></summary>

- **库的作用：**基于算子分裂方法的凸二次规划求解器，适合稀疏问题、控制和参数化优化。
- **测试调用：**`OSQPCscMatrix_new()` 创建 CSC 矩阵，`osqp_setup()` 初始化求解器，核心计时调用 `osqp_solve()`，最后 `osqp_cleanup()`。
- **计算内容：**构造 524288 个变量的稀疏二次规划及约束，使用已知解为全 1 向量的实例检查结果。
- **校验：**要求调用成功且状态为 `OSQP_SOLVED`，解向量所有值有限，最大绝对误差 `< 1e-6`。计时仅覆盖求解调用，不含 setup。

源码：[ARM](arm/osqp/benchmark.c) · [SW](sw/osqp/benchmark.c) · [HG](hg/osqp/benchmark.c)

</details>

### 03 · 科学计算与方程求解

<a id="hypre"></a>
<details>
<summary><strong>hypre — 三维结构网格矩阵向量乘</strong></summary>

- **库的作用：**大规模并行线性系统求解与预条件库，提供多重网格等方法，以及结构化、半结构化和通用稀疏接口。
- **测试调用：**通过 `HYPRE_StructGrid*`、`HYPRE_StructStencil*`、`HYPRE_StructMatrix*` 和 `HYPRE_StructVector*` 接口构造问题，核心调用 `HYPRE_StructMatrixMatvec()`。
- **计算内容：**在 `48³` 周期网格上建立七点模板，连续执行 1500 步矩阵向量乘，模拟热扩散型更新。
- **校验：**与解析衰减形式比较，要求最大绝对误差 `≤ 1e-10`。本用例测试 matvec，不调用完整多重网格求解流程。

源码：[ARM](arm/hypre/benchmark.c) · [SW](sw/hypre/benchmark.c) · [HG](hg/hypre/benchmark.c)

</details>

<a id="mfem"></a>
<details>
<summary><strong>MFEM — 有限元库中的稠密矩阵内核</strong></summary>

- **库的作用：**有限元离散与偏微分方程计算库，提供网格、有限元空间、算子和求解相关组件。
- **测试调用：**`benchmark.c → library_call(...) → mfem::MultABt(first, second, result)`；包装层用 `mfem::DenseMatrix` 映射输入输出。
- **计算内容：**对 `256 × 256` 矩阵计算 `C = A × Bᵀ`，重复调用 64 次并输出结果首尾采样值。
- **测试范围：**覆盖有限元计算中使用的稠密矩阵运算，不包含网格装配或完整 PDE 求解。

源码：[ARM](arm/mfem-master/benchmark.c) · [SW](sw/mfem-master/benchmark.c) · [HG](hg/mfem-master/benchmark.c)

</details>

<a id="mumps"></a>
<details>
<summary><strong>MUMPS — PORD 图排序</strong></summary>

- **库的作用：**多重波前稀疏直接求解器，用于稀疏线性系统的分析、分解和回代；排序可减少后续分解的填充和工作量。
- **测试调用：**定义 `BENCHMARK_WEIGHTED` 时调用 `mumps_pord_wnd()`，否则调用 `mumps_pord()`。核对到的原配置为 `weighted`。
- **计算内容：**构造 `40³` 个顶点的三维网格邻接图；加权分支设置顶点权重，执行 PORD 排序并打印工作数组采样值。
- **测试范围：**覆盖排序阶段，不包含完整 MUMPS 数值分解或线性系统求解。计时标签固定写为 `mumps_pord_wnd`，判断实际分支应以编译宏为准。

源码：[ARM](arm/mumps-superbuild-main/benchmark.c) · [SW](sw/mumps-superbuild-main/benchmark.c) · [HG](hg/mumps-superbuild-main/benchmark.c)

</details>

<a id="petsc"></a>
<details>
<summary><strong>PETSc — 多项式基及导数求值</strong></summary>

- **库的作用：**可扩展科学计算工具集，提供向量、矩阵、线性 / 非线性求解器、时间推进和离散化工具。
- **测试调用：**初始化后重复执行 `PetscDTPKDEvalJet(3, 64, points, 4, 2, values)`，最后释放内存并调用 `PetscFinalize()`。
- **计算内容：**在三维的 64 个点上计算最高 4 次的 Proriol–Koornwinder–Dubiner 多项式基及到 2 阶的导数，入口重复调用 2048 次。
- **结果含义：**打印输出数组采样值。本用例使用 PETSc 的离散化工具内核，不执行 KSP 或 SNES 求解。

源码：[ARM](arm/petsc/benchmark.c) · [SW](sw/petsc/benchmark.c) · [HG](hg/petsc/benchmark.c)

</details>

<a id="slepc"></a>
<details>
<summary><strong>SLEPc — 多边形区域内外判断</strong></summary>

- **库的作用：**基于 PETSc 的大规模特征值与奇异值问题求解库，提供谱计算及相关区域、函数工具。
- **测试调用：**`RGCreate()`、`RGSetType(..., RGPOLYGON)`、`RGPolygonSetVertices()` 构造区域，核心调用 `RGCheckInside()`。
- **计算内容：**创建 28 个顶点的多边形，对 65536 个复平面点反复执行区域内外分类，累计分类结果并输出。
- **测试范围：**测试谱计算使用的区域判断工具，不执行完整特征值求解。

源码：[ARM](arm/slepc-main/benchmark.c) · [SW](sw/slepc-main/benchmark.c) · [HG](hg/slepc-main/benchmark.c)

</details>

<a id="sundials"></a>
<details>
<summary><strong>SUNDIALS — 稠密 QR 分解</strong></summary>

- **库的作用：**常微分方程、微分代数方程、非线性系统及灵敏度分析的软件套件，内含线性代数支持模块。
- **测试调用：**核心计时调用 `SUNDlsMat_DenseGEQRF()`；验证阶段调用 `SUNDlsMat_DenseORMQR()` 应用分解产生的正交变换。
- **计算内容：**对 1000 阶稠密矩阵执行 QR 分解，使用已构造的右端向量检查分解结果的一致性。
- **校验：**检查输出有限性，并要求归一化误差 `< 1e-9`。计时不包含验证阶段的 ORMQR，也不包含 ODE 时间积分。

源码：[ARM](arm/sundials/benchmark.c) · [SW](sw/sundials/benchmark.c) · [HG](hg/sundials/benchmark.c)

</details>

<a id="superlu"></a>
<details>
<summary><strong>SuperLU — 下三角系统求解内核</strong></summary>

- **库的作用：**基于稀疏 LU 分解的直接求解库，用于一般稀疏线性系统。
- **测试调用：**入口直接调用 SuperLU 内部的 `dlsolve()`。
- **计算内容：**构造 512 阶矩阵，对 8192 个右端向量逐个执行下三角求解，计时覆盖整个调用循环。
- **结果含义：**输出解数组中的一个采样值；当前入口没有残差校验，也不执行完整稀疏 LU 分解。

源码：[ARM](arm/superlu-master/benchmark.c) · [SW](sw/superlu-master/benchmark.c) · [HG](hg/superlu-master/benchmark.c)

</details>

### 04 · 网格与图处理

<a id="metis"></a>
<details>
<summary><strong>METIS — 网格到图的转换</strong></summary>

- **库的作用：**图划分、有限元网格划分及稀疏矩阵排序工具，常用于任务分区与减少求解开销。
- **测试调用：**`TARGET_DUAL=1` 时为 `METIS_MeshToDual()`，否则为 `METIS_MeshToNodal()`；核对到的原配置是 `dual`。
- **计算内容：**构造 `40 × 40 × 40` 个八节点单元，转换为单元对偶图，或按另一分支转换为节点图；重复 16 次，并使用 `METIS_Free()` 释放返回的邻接数组。
- **结果含义：**累计邻接项数量并打印；检查 API 返回值是否为 `METIS_OK`。计时标签固定写为 `METIS_MeshToDual`，不随宏分支变化。

源码：[ARM](arm/METIS-master/benchmark.c) · [SW](sw/METIS-master/benchmark.c) · [HG](hg/METIS-master/benchmark.c)

</details>

<a id="scotch"></a>
<details>
<summary><strong>Scotch — 网格节点图构建</strong></summary>

- **库的作用：**图划分、图映射、网格处理和稀疏矩阵排序库，服务于并行任务分配与科学计算。
- **测试调用：**使用 `SCOTCH_meshInit()`、`SCOTCH_meshBuildElem()` 建立网格；`TARGET_DUAL=0` 时调用 `SCOTCH_meshGraph()`，为 1 时调用 `SCOTCH_meshGraphDual()`。
- **计算内容：**核对到的原配置为 `nodal`，即生成节点图。入口通过 `SCOTCH_graphSize()` 读取图规模，累计结果，随后释放图与网格。
- **测试范围：**测量网格转图，不执行图分区算法。实际测试分支由 `TARGET_DUAL` 决定。

源码：[ARM](arm/scotch-master/benchmark.c) · [SW](sw/scotch-master/benchmark.c) · [HG](hg/scotch-master/benchmark.c)

</details>

### 05 · 信号处理与定点计算

<a id="kissfft"></a>
<details>
<summary><strong>KissFFT — 快速傅里叶变换</strong></summary>

- **库的作用：**轻量 FFT 实现，支持复数、实数及多维快速傅里叶变换。
- **测试调用：**`TARGET_KIND=1` 调用 `kiss_fft()`；为 2 时调用 `kiss_fftr()`；其他值调用 `kiss_fftnd()`。相应计划通过 `kiss_fft_alloc()`、`kiss_fftr_alloc()` 或 `kiss_fftnd_alloc()` 创建。
- **计算内容：**核对到的原配置为 `complex`，即 5120 点复数 FFT；重复调用 4096 次。多维备用路径的维度为 `64 × 80`。
- **结果含义：**打印一个频域采样的实部与虚部；当前入口没有完整参考 DFT 校验。计划创建在核心计时范围之外。

源码：[ARM](arm/kissfft-master/benchmark.c) · [SW](sw/kissfft-master/benchmark.c) · [HG](hg/kissfft-master/benchmark.c)

</details>

<a id="libfixmath"></a>
<details>
<summary><strong>libfixmath — 定点 FFT</strong></summary>

- **库的作用：**提供定点数运算及数学函数，适合需要固定数值格式或缺少高效浮点硬件的场景。
- **测试调用：**核心调用 `fix16_fft()`；通过 `fix16_to_dbl()` 将输出转为浮点数以进行结果比较。
- **计算内容：**构造含两个频率分量的 256 点字节信号，重复执行 FFT 3530 次；在计时区间外用直接 DFT 计算归一化参考结果。
- **校验：**检查实部、虚部最大绝对误差 `≤ 0.1`，并检查计时、误差和加权校验值的有限性；输出 `valid=true/false`。

源码：[ARM](arm/libfixmath/benchmark.c) · [SW](sw/libfixmath/benchmark.c) · [HG](hg/libfixmath/benchmark.c)

</details>

<a id="wavelib"></a>
<details>
<summary><strong>wavelib — 离散小波变换与重构</strong></summary>

- **库的作用：**小波信号处理库，提供离散小波变换、逆变换等多尺度分析工具。
- **测试调用：**`wave_init("db16")` 与 `wt_init(..., "dwt", ..., 4)` 创建对象，`setDWTExtension(..., "per")` 选择周期延拓，`setWTConv(..., "direct")` 选择直接卷积；核心计时调用 `dwt()`，校验阶段调用 `idwt()`。
- **计算内容：**对 16384 点混合信号执行 4 层 db16 小波变换，共重复 51 次，再做一次逆变换恢复输入。
- **校验：**要求重构最大绝对误差 `≤ 1e-8`，并检查变换系数、输出及校验值的有限性。逆变换不计入 DWT 核心耗时。

源码：[ARM](arm/wavelib/benchmark.c) · [SW](sw/wavelib/benchmark.c) · [HG](hg/wavelib/benchmark.c)

</details>

<a id="configuration"></a>
## 配置与平台差异

### 编译选择决定实际调用

以下是核对原项目包装源码和构建文件时的选择；本仓库不附带这些构建文件。重新构建时，需要让入口与包装层采用一致的配置。

| 用例 | 核对到的选择 | 需要保留的配置或实现 |
| :--- | :--- | :--- |
| Armadillo | `conv2` | `conv2.cpp`，入口定义 `INPUT_SIZE=1049537` |
| Blaze | `transpose` | `transpose.cpp` 实现 `blaze_kernel()` |
| Ceres Solver | `pow` | 包装层 `MATH_FUNCTION=pow` |
| CppAD | `runge` | 入口 `TARGET_KIND=1`，配套 `runge.cpp` |
| Eigen | 包装层 case 3 | 包装层 `DEFAULT_CASE=3`；入口差异见下方说明 |
| Ginkgo | case 2 | 入口与包装层均使用 `DEFAULT_CASE=2` |
| HiGHS | `factor` | `factor.cpp` 实现 `library_call()` |
| Ipopt | `bound` | `bound.cpp` 实现 `library_call()` |
| KissFFT | `complex` | `TARGET_KIND=1` |
| METIS | `dual` | `TARGET_DUAL=1` |
| MFEM | `transpose` | `transpose.cpp` 实现 `library_call()` |
| MUMPS | `weighted` | 定义 `BENCHMARK_WEIGHTED` |
| Scotch | `nodal` | `TARGET_DUAL=0` |

> [!IMPORTANT]
> Eigen 的 ARM、SW 入口包含文件内的 `#define DEFAULT_CASE 1`，其入口矩阵规模为 320；原构建文件对独立的 C++ 包装层选择 case 3。HG 入口没有该文件内定义，按 case 3 构建时规模为 1000。源文件保留原样，因此跨平台比较前必须核对入口规模和包装层算法。仅传入 `-DDEFAULT_CASE=3` 不能消除源文件中随后出现的重新定义。

### 平台与文件布局

- ARM、SW 的 Armadillo 目录名为 `armadillo`，HG 为 `armadillo-9.500.x`。
- ARM 的 Eigen、Ginkgo 入口显式绑定 CPU 68；SW 对应入口读取当前 CPU 编号，HG 对应入口没有同样的绑定代码。运行时需要匹配实际机器和作业配置。
- SW、HG 的 METIS 与 Scotch 入口原名为 `mesh.c`，SLEPc 为 `inside.c`，SuiteSparse 为 `scatter.c`，SuperLU 为 `triangular.c`；本仓库仅将这些本地副本统一命名为 `benchmark.c`，内容未修改。
- 三平台使用的包装实现可能具有不同计时范围。例如核对到的 ARM、SW 部分包装层带有 `core_begin()` / `core_end()`，HG 对应实现未必包含相同计时。函数相同不代表耗时统计口径相同。

<a id="helpers"></a>
## 辅助头文件

| 平台内相对路径 | 作用 | 使用范围 |
| :--- | :--- | :--- |
| `build-support/core-timing.h` | `core_begin()` / `core_end()` 记录核心阶段耗时并在退出时输出 | 14 个入口直接引用；原项目部分包装层也会引用 |
| `libfixmath/bench_common.h` | `clock_seconds()` 计时，`finish()` 汇总误差、校验值和状态 | libfixmath |
| `wavelib/bench_common.h` | 同类计时与结果校验辅助函数 | wavelib |

三个平台各保存 3 个文件，共 9 个。它们不引用第三方数值库或其他自定义头文件；使用 POSIX 的 `clock_gettime`，其中 `core-timing.h` 还使用 GNU 风格内联汇编。

<details>
<summary>查看直接引用 core-timing.h 的 14 个用例</summary>

`blaze-master`、`ceres-solver-master`、`hypre`、`kissfft-master`、`METIS-master`、`mfem-master`、`mumps-superbuild-main`、`osqp`、`petsc`、`scotch-master`、`slepc-main`、`SuiteSparse-stable`、`sundials`、`superlu-master`。

</details>

保留目录关系即可满足这些辅助头文件的相对引用。`fix16.h`、`wavelib.h`、`metis.h` 等库头文件以及包装函数实现仍由配套项目提供。

<a id="usage"></a>
## 使用方法

### 1. 获取与浏览

```bash
git clone https://github.com/MultiSolvers/MultiSolvers.git
cd MultiSolvers
```

根据平台和库选择入口，例如 `arm/hypre/benchmark.c`。可使用编辑器对照三平台版本，或运行：

```bash
git diff --no-index -- arm/hypre/benchmark.c hg/hypre/benchmark.c
```

此命令只比较文件；存在差异时退出码为 1。

### 2. 接入配套构建环境

1. 在独立实验目录中准备与目标平台匹配的编译器、原项目源码、库版本及构建环境。
2. 将选中的 `benchmark.c` 及其辅助头文件接入该副本，保留 `../build-support/core-timing.h` 或同目录 `bench_common.h` 的引用关系。
3. 对包装调用型用例，补齐原项目的 C++ 包装实现及库链接配置；`library_call` 等名称不是第三方库的通用 API。
4. 按[配置说明](#configuration)核对宏定义、输入规模和目标算法。对原来另名保存的入口，可在实验副本中恢复原文件名，或调整副本的构建入口。
5. 使用对应项目的构建流程生成可执行程序；C 入口和 C++ 包装层需按原项目约定分别编译、正确链接。

本仓库不提供通用的一条编译命令。各库的版本、整数宽度、BLAS / LAPACK、MPI 和编译选项等要求，应以原项目配置为准。

### 3. 运行与记录

在对应平台运行生成的程序；需要调度系统的环境，应按集群要求提交任务。记录平台、编译器、库版本、优化选项、宏定义、输入规模、线程数、CPU 绑定、重复次数和计时范围，再进行性能比较。

<a id="results"></a>
## 计时与结果校验

### 怎样理解输出

| 输出项 | 含义 | 阅读方式 |
| :--- | :--- | :--- |
| `REAL_CORE_STAGE` | 阶段名称、累计秒数及记录次数，输出到 stderr | `core-timing.h` 的次数是 `core_end()` 记录次数，未必等于内部库调用次数 |
| `REAL_CORE_SECONDS` | 已记录核心阶段的耗时合计，输出到 stderr | 不等于整进程耗时；未打点的初始化、分配或验证不会自动计入 |
| `max_error` / `max_relative_error` | 用例报告的误差 | 以源码里的计算式为准，不仅看字段名称 |
| `checksum`、采样值、计数 | 观察输出或检查计算结果的辅助信息 | 只打印这些字段不代表做了完整正确性验证 |
| `valid=true/false` | `bench_common.h` 的综合校验结果 | 检查正耗时、有限值和用例误差阈值 |

### 显式数值校验

| 用例 | 校验对象 | 源码判定条件 |
| :--- | :--- | :--- |
| Eigen | 解向量与全 1 向量的最大绝对误差 | `< 1e-8` |
| Ginkgo | 包装层返回的误差；case 2 为解与全 1 的最大绝对误差 | 有限且 `< 1e-8` |
| hypre | 热扩散型 matvec 更新与解析衰减结果 | `≤ 1e-10` |
| OSQP | 求解状态、解的有限性、与全 1 的最大绝对误差 | `OSQP_SOLVED` 且误差 `< 1e-6` |
| SUNDIALS | QR 分解后重构关系的归一化误差 | `< 1e-9` |
| libfixmath | 定点 FFT 与归一化直接 DFT 的实部 / 虚部误差 | `≤ 0.1`，并通过 `finish()` 检查 |
| wavelib | 逆小波重构与原信号的最大绝对误差 | `≤ 1e-8`，并通过 `finish()` 检查 |

其余入口主要打印采样值、计数或返回信息，部分还检查 API 状态；不应把这些输出等同于完整数值正确性验证。

---

<div align="center">

**3 个平台 · 22 个库 · 66 个测试入口**

函数说明依据收录源码及配套实现核对；本次文档整理未执行编译、运行或性能测量。

[返回顶部](#multisolvers)

</div>
