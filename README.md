# BEMBO, Natalie Marielle G.
# LBYARCH S30G
# SAXPY (A*X + Y) Kernel

## Project Overview
A performance and correctness comparison of the single-precision **SAXPY** kernel ($Z[i] = A \times X[i] + Y[i]$) 
written in C and x86-64 assembly:
**C Kernel:** Standard loop used as the baseline benchmark and the reference answer key to verify correctness.
**x86-64 Kernel:** MASM x64 kernel utilizing scalar SIMD registers (`xmm0`, `xmm1`) and scalar single-precision instructions (`movss`, `mulss`, `addss`).


## Specification 
**Input:** Integer vector length $n$, random single-precision float scalar $A$, and single-precision float vectors $X$, $Y$, and $Z$.
**Timing:** High-resolution timing (`QueryPerformanceCounter`) wrapping only the kernel execution, with 30 runs per vector size.
**Vector Sizes:** $n = 2^{20}$, $2^{24}$, and $2^{29}$
**Verification & Output:** Displays the first 10 elements of output vector $Z$ for both kernels and validates every element of the x86-64 output against the C answer key.

## How to Run

```shell
ml64 /c saxpy_asm.asm && cl /TC /Od main.c saxpy_asm.obj /Fe:SAXPY_Project.exe
SAXPY_Project.exe
```

*Alternatively, open `SAXPY_Project.sln` in Visual Studio (`x64` configuration) and press **Ctrl + F5** to run.*

---

## 1. Execution Time (30 run, kernel only)

| Vector Size  | Elements  | C Kernel (ms) | x86-64 Kernel (ms) |
| :--- | :---: | :---: | :---: |
| **$2^{20}$** |  1048576  |    1.7565     |       0.9494       |
| **$2^{24}$** |  16777216 |    26.7559    |       12.1792      |
| **$2^{29}$** | 536870912 |   887.2952    |       417.3904     |

Across all vector sizes, the scalar SIMD assembly kernel consistently executes in roughly half the time of the C baseline.
C kernel repeatedly reads and writes loop counters, pointers, and intermediate values to stack memory each iteration, 
whereas x86-64 Kernel retains scalar A in xmm1, base pointers in r8–r10, and the loop index in rax to run movss, mulss, and addss directly in CPU registers. 
Runtime scales roughly linearly with input size. Once the working set reaches 2^{29} elements (8 GB across four single-precision vectors), 
it far exceeds L3 cache capacity and leaves both implementations primarily limited by system RAM bandwidth.

## 2. Program Output & Correctness Check

Both kernels were validated against the C reference implementation. 
The console output below shows both the **C kernel output** and the **x86-64 assembly kernel output** across all tested vector sizes, confirming that the first 10 elements of $Z$ match identically and pass the automated correctness check (`0 errors`).

![C and x86-64 Kernel Output & Correctness Check](output.png)