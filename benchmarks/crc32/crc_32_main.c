// benchmarks/crc32/crc32_main.c

#include "util.h"      // riscv-tests/common/util.h
#include "support.h"   // benchmarks/em_support/support.h

int main(int argc, char* argv[])
{
    // 一次性的基准初始化（这里是空函数，但接口保持一致）
    initialise_benchmark();

#if PREALLOCATE
    // 与 median / aha-mont64 一样，预热 cache（可选）
    warm_caches(1);
#endif

    // 真正计时区间
    setStats(1);
    int r = benchmark();          // r = benchmark_body 返回值
    setStats(0);

    // 用 Embench 提供的验证函数判断是否正确
    int ok = verify_benchmark(r); // crc32.c 中是 return 11433 == r;

    return ok ? 0 : 1;
}
