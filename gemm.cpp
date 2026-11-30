/*
请注意，你的代码不能出现任何 int/short/char/float/double/auto 等局部变量/函数传参，我们仅允许使用 reg 定义的寄存器变量。
其中 reg 等价于一个 int。

你不能自己申请额外的内存，即不能使用 new/malloc，作为补偿我们传入了一段 buffer，大小为 BUFFER_SIZE = 64，你可以视情况使用。

我们的数组按照 A, B, C, buffer 的顺序在内存上连续紧密排列，且 &A = 0x30000000（这是模拟的设定，不是 A 的真实地址）

如果你需要以更自由的方式访问内存，你可以以相对 A 的方式访问，比如 A[100]，用 *(0x30000000) 是无法访问到的。

如果你有定义常量的需求（更严谨的说法是，你想定义的是汇编层面的立即数，不应该占用寄存器），请参考下面这种方式使用宏定义来完成。
*/

#include "cachelab.h"

#define m case0_m
#define n case0_n
#define p case0_p

// 我们用这个 2*2*2 的矩阵乘法来演示寄存器是怎么被分配的
void gemm_case0(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{ // allocate 0 1 2 3
  for (reg i = 0; i < m; ++i)
  { // allocate 4
    for (reg j = 0; j < p; ++j)
    {               // allocate 5
      reg tmpc = 0; // allocate 6
      for (reg k = 0; k < n; ++k)
      {                          // allocate 7
        reg tmpa = A[i * n + k]; // allocate 8
        reg tmpb = B[k * p + j]; // allocate 9
        tmpc += tmpa * tmpb;
      } // free 9 8
      // free 7
      C[i * p + j] = tmpc;
    } // free 6
    // free 5
  }
  // free 4
} // free 3 2 1 0

#undef m
#undef n
#undef p

#define m case1_m
#define n case1_n
#define p case1_p



void gemm_case1(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
    (void)buffer;

    for (reg i0 = 0; i0 < m; i0 += 4)
    {
        for (reg j0 = 0; j0 < p; j0 += 4)
        {
            reg acc[16];
            reg av[4];
            reg bv[4];

            for (reg t = 0; t < 16; ++t)
            {
                acc[t] = 0;
            }

            for (reg k = 0; k < n; ++k)
            {
                av[0] = A[(i0 + 0) * n + k];
                av[1] = A[(i0 + 1) * n + k];
                av[2] = A[(i0 + 2) * n + k];
                av[3] = A[(i0 + 3) * n + k];

                bv[0] = B[k * p + j0 + 0];
                bv[1] = B[k * p + j0 + 1];
                bv[2] = B[k * p + j0 + 2];
                bv[3] = B[k * p + j0 + 3];

                acc[0]  += av[0] * bv[0];
                acc[1]  += av[0] * bv[1];
                acc[2]  += av[0] * bv[2];
                acc[3]  += av[0] * bv[3];

                acc[4]  += av[1] * bv[0];
                acc[5]  += av[1] * bv[1];
                acc[6]  += av[1] * bv[2];
                acc[7]  += av[1] * bv[3];

                acc[8]  += av[2] * bv[0];
                acc[9]  += av[2] * bv[1];
                acc[10] += av[2] * bv[2];
                acc[11] += av[2] * bv[3];

                acc[12] += av[3] * bv[0];
                acc[13] += av[3] * bv[1];
                acc[14] += av[3] * bv[2];
                acc[15] += av[3] * bv[3];
            }

            C[(i0 + 0) * p + j0 + 0] = acc[0];
            C[(i0 + 0) * p + j0 + 1] = acc[1];
            C[(i0 + 0) * p + j0 + 2] = acc[2];
            C[(i0 + 0) * p + j0 + 3] = acc[3];

            C[(i0 + 1) * p + j0 + 0] = acc[4];
            C[(i0 + 1) * p + j0 + 1] = acc[5];
            C[(i0 + 1) * p + j0 + 2] = acc[6];
            C[(i0 + 1) * p + j0 + 3] = acc[7];

            C[(i0 + 2) * p + j0 + 0] = acc[8];
            C[(i0 + 2) * p + j0 + 1] = acc[9];
            C[(i0 + 2) * p + j0 + 2] = acc[10];
            C[(i0 + 2) * p + j0 + 3] = acc[11];

            C[(i0 + 3) * p + j0 + 0] = acc[12];
            C[(i0 + 3) * p + j0 + 1] = acc[13];
            C[(i0 + 3) * p + j0 + 2] = acc[14];
            C[(i0 + 3) * p + j0 + 3] = acc[15];
        }
    }
}

#undef m
#undef n
#undef p



#define m case2_m
#define n case2_n
#define p case2_p

void gemm_case2(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
    (void)buffer;

    for (reg i0 = 0; i0 < m; i0 += 4)
    {
        for (reg j0 = 0; j0 < p; j0 += 4)
        {
            reg acc[16];
            reg av[4];
            reg bv[4];

            for (reg t = 0; t < 16; ++t)
            {
                acc[t] = 0;
            }

            for (reg k = 0; k < n; ++k)
            {
                av[0] = A[(i0 + 0) * n + k];
                av[1] = A[(i0 + 1) * n + k];
                av[2] = A[(i0 + 2) * n + k];
                av[3] = A[(i0 + 3) * n + k];

                bv[0] = B[k * p + j0 + 0];
                bv[1] = B[k * p + j0 + 1];
                bv[2] = B[k * p + j0 + 2];
                bv[3] = B[k * p + j0 + 3];

                acc[0]  += av[0] * bv[0];
                acc[1]  += av[0] * bv[1];
                acc[2]  += av[0] * bv[2];
                acc[3]  += av[0] * bv[3];

                acc[4]  += av[1] * bv[0];
                acc[5]  += av[1] * bv[1];
                acc[6]  += av[1] * bv[2];
                acc[7]  += av[1] * bv[3];

                acc[8]  += av[2] * bv[0];
                acc[9]  += av[2] * bv[1];
                acc[10] += av[2] * bv[2];
                acc[11] += av[2] * bv[3];

                acc[12] += av[3] * bv[0];
                acc[13] += av[3] * bv[1];
                acc[14] += av[3] * bv[2];
                acc[15] += av[3] * bv[3];
            }

            C[(i0 + 0) * p + j0 + 0] = acc[0];
            C[(i0 + 0) * p + j0 + 1] = acc[1];
            C[(i0 + 0) * p + j0 + 2] = acc[2];
            C[(i0 + 0) * p + j0 + 3] = acc[3];

            C[(i0 + 1) * p + j0 + 0] = acc[4];
            C[(i0 + 1) * p + j0 + 1] = acc[5];
            C[(i0 + 1) * p + j0 + 2] = acc[6];
            C[(i0 + 1) * p + j0 + 3] = acc[7];

            C[(i0 + 2) * p + j0 + 0] = acc[8];
            C[(i0 + 2) * p + j0 + 1] = acc[9];
            C[(i0 + 2) * p + j0 + 2] = acc[10];
            C[(i0 + 2) * p + j0 + 3] = acc[11];

            C[(i0 + 3) * p + j0 + 0] = acc[12];
            C[(i0 + 3) * p + j0 + 1] = acc[13];
            C[(i0 + 3) * p + j0 + 2] = acc[14];
            C[(i0 + 3) * p + j0 + 3] = acc[15];
        }
    }
}

#undef m
#undef n
#undef p




#define m case3_m
#define n case3_n
#define p case3_p

void gemm_case3(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
    (void)buffer;

    // 每次计算 2 行、9 列
    for (reg i0 = 0; i0 < (m / 2) * 2; i0 += 2)
    {
        for (reg j0 = 0; j0 < (p / 9) * 9; j0 += 9)
        {
            reg acc[18];
            reg av[2];
            reg bv[9];

            for (reg t = 0; t < 18; ++t)
            {
                acc[t] = 0;
            }

            for (reg k = 0; k < n; ++k)
            {
                av[0] = A[(i0 + 0) * n + k];
                av[1] = A[(i0 + 1) * n + k];

                bv[0] = B[k * p + j0 + 0];
                bv[1] = B[k * p + j0 + 1];
                bv[2] = B[k * p + j0 + 2];
                bv[3] = B[k * p + j0 + 3];
                bv[4] = B[k * p + j0 + 4];
                bv[5] = B[k * p + j0 + 5];
                bv[6] = B[k * p + j0 + 6];
                bv[7] = B[k * p + j0 + 7];
                bv[8] = B[k * p + j0 + 8];

                acc[0] += av[0] * bv[0];
                acc[1] += av[0] * bv[1];
                acc[2] += av[0] * bv[2];
                acc[3] += av[0] * bv[3];
                acc[4] += av[0] * bv[4];
                acc[5] += av[0] * bv[5];
                acc[6] += av[0] * bv[6];
                acc[7] += av[0] * bv[7];
                acc[8] += av[0] * bv[8];

                acc[9] += av[1] * bv[0];
                acc[10] += av[1] * bv[1];
                acc[11] += av[1] * bv[2];
                acc[12] += av[1] * bv[3];
                acc[13] += av[1] * bv[4];
                acc[14] += av[1] * bv[5];
                acc[15] += av[1] * bv[6];
                acc[16] += av[1] * bv[7];
                acc[17] += av[1] * bv[8];
            }

            C[(i0 + 0) * p + j0 + 0] = acc[0];
            C[(i0 + 0) * p + j0 + 1] = acc[1];
            C[(i0 + 0) * p + j0 + 2] = acc[2];
            C[(i0 + 0) * p + j0 + 3] = acc[3];
            C[(i0 + 0) * p + j0 + 4] = acc[4];
            C[(i0 + 0) * p + j0 + 5] = acc[5];
            C[(i0 + 0) * p + j0 + 6] = acc[6];
            C[(i0 + 0) * p + j0 + 7] = acc[7];
            C[(i0 + 0) * p + j0 + 8] = acc[8];

            C[(i0 + 1) * p + j0 + 0] = acc[9];
            C[(i0 + 1) * p + j0 + 1] = acc[10];
            C[(i0 + 1) * p + j0 + 2] = acc[11];
            C[(i0 + 1) * p + j0 + 3] = acc[12];
            C[(i0 + 1) * p + j0 + 4] = acc[13];
            C[(i0 + 1) * p + j0 + 5] = acc[14];
            C[(i0 + 1) * p + j0 + 6] = acc[15];
            C[(i0 + 1) * p + j0 + 7] = acc[16];
            C[(i0 + 1) * p + j0 + 8] = acc[17];
        }
    }

    // 处理最后一行
    for (reg i = (m / 2) * 2; i < m; ++i)
    {
        for (reg j = 0; j < p; ++j)
        {
            reg sum = 0;

            for (reg k = 0; k < n; ++k)
            {
                reg a = A[i * n + k];
                reg b = B[k * p + j];
                sum += a * b;
            }

            C[i * p + j] = sum;
        }
    }
}

#undef m
#undef n
#undef p