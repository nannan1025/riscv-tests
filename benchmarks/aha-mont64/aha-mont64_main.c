// benchmarks/aha-mont64/main.c

#include "util.h"      // 来自 riscv-tests/common/util.h
#include "support.h"   // 来自 benchmarks/em_support/support.h
int main(int argc, char* argv[])
{
    // 一次性初始化 Embench 的输入（in_a/in_b/in_m 等）
    initialise_benchmark();

#if PREALLOCATE
    // 可选：预热 cache，和 median 一样用 PREALLOCATE 宏控制
    warm_caches(1);
#endif

    // 正式计时区间
    setStats(1);
    int r = benchmark();          // r = 错误个数，见 mont64.c 最后的逻辑
    setStats(0);

    // 使用 Embench 的验证函数
    int ok = verify_benchmark(r); // mont64.c 中是：return 0 == r;

    // 这里你可以选择纯 return，或者用 pass()/fail()，两种都 OK
    if (ok)
        return 0;
    else
        return 1;
}
