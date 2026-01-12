// benchmarks/huffbench/huffbench_main.c

#include "util.h"      // riscv-tests/common/util.h 里有 setStats、printf 等
#include "support.h"   // benchmarks/em_support/support.h（你已经在用）

int main(int argc, char* argv[])
{
    // Embench 标准初始化
    initialise_benchmark();

#if PREALLOCATE
    // 可选：预热缓存、预分配（看你是否想保持和 riscv-tests 风格一致）
    warm_caches(1);
#endif

    // 计数区间（riscv-tests 的惯用做法）
    setStats(1);
    int r = benchmark();
    setStats(0);

    // 使用 Embench 提供的正确性检查
    int ok = verify_benchmark(r);

    // riscv-tests 这边，main 返回值 -> syscalls.c 的 exit(ret)
    // 0 = pass, 非0 = fail
    return ok ? 0 : 1;
}
