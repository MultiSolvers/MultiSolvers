# 三平台数值计算测试用例集

本仓库按 ARM（`arm`）、申威（`sw`）和海光（`hg`）三个平台，收录数学库/求解器自适应适配相关的测试入口源码，用于在配套环境中复现和扩展测试。

每个平台包含 **22 个用例目录**，每个用例目录包含一个 `benchmark.c`，合计 **66 个测试入口源码文件**。另外收录 **9 个计时与校验辅助头文件**，每个平台各 3 个。源码取自各平台指定项目的工作目录。

这是测试入口源码及少量辅助头文件的集合。第三方库及其头文件、包装函数实现、构建脚本、输入数据及测试结果均不在收录范围内，因此不能仅凭本仓库直接完成全部用例的编译运行。

## 目录结构

```text
multi-platform-benchmarks/
├── README.md
├── arm/                         # ARM：22 个用例及 1 个辅助目录
│   ├── build-support/
│   │   └── core-timing.h
│   ├── armadillo/
│   │   └── benchmark.c
│   ├── CppAD-main/
│   │   └── benchmark.c
│   ├── libfixmath/
│   │   ├── benchmark.c
│   │   └── bench_common.h
│   ├── wavelib/
│   │   ├── benchmark.c
│   │   └── bench_common.h
│   └── ...
├── sw/                          # 申威：22 个用例，辅助文件布局同 arm
│   ├── armadillo/
│   │   └── benchmark.c
│   └── ...
└── hg/                          # 海光：22 个用例，辅助文件布局同 arm
    ├── armadillo-9.500.x/
    │   └── benchmark.c
    └── ...
```

目录名称保留各平台原有命名，其中海光的 Armadillo 目录为 `armadillo-9.500.x`，另两个平台为 `armadillo`。相同用例在不同平台上的源码可能相同，也可能存在配置或实现差异；请始终选择对应平台的文件。

## 用例清单

下表每个目录中均包含 `benchmark.c`。关联库一栏用于识别用例所属项目，不表示入口覆盖了该库的全部功能。

| 序号 | 关联库 | arm 目录 | sw 目录 | hg 目录 |
| --- | --- | --- | --- | --- |
| 1 | Armadillo | `armadillo` | `armadillo` | `armadillo-9.500.x` |
| 2 | Blaze | `blaze-master` | `blaze-master` | `blaze-master` |
| 3 | Ceres Solver | `ceres-solver-master` | `ceres-solver-master` | `ceres-solver-master` |
| 4 | CppAD | `CppAD-main` | `CppAD-main` | `CppAD-main` |
| 5 | Eigen | `eigen-master` | `eigen-master` | `eigen-master` |
| 6 | Ginkgo | `ginkgo-develop` | `ginkgo-develop` | `ginkgo-develop` |
| 7 | HiGHS | `HiGHS-master` | `HiGHS-master` | `HiGHS-master` |
| 8 | hypre | `hypre` | `hypre` | `hypre` |
| 9 | Ipopt | `Ipopt-stable-3.14` | `Ipopt-stable-3.14` | `Ipopt-stable-3.14` |
| 10 | KissFFT | `kissfft-master` | `kissfft-master` | `kissfft-master` |
| 11 | libfixmath | `libfixmath` | `libfixmath` | `libfixmath` |
| 12 | METIS | `METIS-master` | `METIS-master` | `METIS-master` |
| 13 | MFEM | `mfem-master` | `mfem-master` | `mfem-master` |
| 14 | MUMPS | `mumps-superbuild-main` | `mumps-superbuild-main` | `mumps-superbuild-main` |
| 15 | OSQP | `osqp` | `osqp` | `osqp` |
| 16 | PETSc | `petsc` | `petsc` | `petsc` |
| 17 | Scotch | `scotch-master` | `scotch-master` | `scotch-master` |
| 18 | SLEPc | `slepc-main` | `slepc-main` | `slepc-main` |
| 19 | SuiteSparse | `SuiteSparse-stable` | `SuiteSparse-stable` | `SuiteSparse-stable` |
| 20 | SUNDIALS | `sundials` | `sundials` | `sundials` |
| 21 | SuperLU | `superlu-master` | `superlu-master` | `superlu-master` |
| 22 | wavelib | `wavelib` | `wavelib` | `wavelib` |

## 已收录的辅助头文件

以下相对路径在 `arm/`、`sw/`、`hg/` 中各保留一份，共 9 个文件。各文件均从对应平台读取并原样保存，只提供计时、结果校验和输出功能，不引用第三方数值库或其他自定义头文件。

| 平台内相对路径 | 使用它的用例 | 用途 |
| --- | --- | --- |
| `build-support/core-timing.h` | `blaze-master`、`ceres-solver-master`、`hypre`、`kissfft-master`、`METIS-master`、`mfem-master`、`mumps-superbuild-main`、`osqp`、`petsc`、`scotch-master`、`slepc-main`、`SuiteSparse-stable`、`sundials`、`superlu-master` | 核心阶段计时、调用次数统计及耗时输出 |
| `libfixmath/bench_common.h` | `libfixmath` | 计时、误差和校验值检查、结果输出 |
| `wavelib/bench_common.h` | `wavelib` | 计时、误差和校验值检查、结果输出 |

`build-support` 是辅助目录，不计入 22 个用例。保留现有目录关系即可满足这两类头文件的引用，无需修改 `benchmark.c`。这些辅助文件使用 POSIX 的 `clock_gettime`，其中 `core-timing.h` 还使用 GNU 风格内联汇编；运行环境和编译器仍需支持对应接口。

`fix16.h`、`wavelib.h`、`metis.h` 等库头文件以及 `library_call` 等包装函数的实现不在此次补充范围内。

## 使用方法

### 1. 浏览与对照源码

根据平台和用例名称打开对应文件，例如：

```text
arm/hypre/benchmark.c
sw/hypre/benchmark.c
hg/hypre/benchmark.c
```

可使用编辑器的文件比较功能查看两个平台的实现差异。安装 Git 后，也可以在仓库根目录运行：

```bash
git diff --no-index -- arm/hypre/benchmark.c hg/hypre/benchmark.c
```

此命令只比较文件；存在差异时退出码为 1。

### 2. 在配套环境中编译

1. 选择目标平台和用例，在独立实验目录中准备与该平台相匹配的编译器、原项目源码和原有构建环境。
2. 根据原项目的构建配置准备所需库头文件、库和包装函数实现，再将选中的测试入口及其已收录的辅助头文件接入该独立副本。对于上表中改名的文件，可在独立副本中恢复原文件名，或调整副本的构建入口以使用 `benchmark.c`。
3. 保留原用例所需的宏定义、头文件搜索路径、库链接参数及平台参数。METIS 的 dual 入口需要 `TARGET_DUAL=1`，Scotch 的 nodal 入口需要 `TARGET_DUAL=0`。
4. 使用对应项目的构建流程生成可执行程序；本仓库不提供统一构建命令。

例如，部分入口引用的 `../build-support/core-timing.h` 或 `bench_common.h` 已包含在本仓库中，需要在实验环境中保留相应目录关系；部分入口只声明并调用 `library_call` 等函数，仍需要链接原项目中的实现。某些用例还使用编译期宏或作业提交配置。这些内容均保留原样，不能把单独的 `benchmark.c` 当作完全自包含的程序。

原项目可能同时编译 C 与 C++ 源码；请按其构建配置选择编译和链接方式，而非仅根据此处统一的 `.c` 文件名判断整个用例的工具链。

### 3. 运行与比较

在与目标平台匹配的运行环境中执行构建出的程序。运行参数、输入规模、线程数及输出含义以对应源码和原项目配置为准；需要作业调度的环境，应按该环境要求提交任务。

进行性能比较时，记录编译器版本、优化选项、库版本、输入规模、线程数、CPU 绑定及计时范围。各平台源码不保证使用完全相同的实验配置，因此不能仅凭平台目录相对应就直接比较耗时。
