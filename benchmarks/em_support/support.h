// benchmarks/em_support/support.h
#ifndef SUPPORT_H
#define SUPPORT_H
#include "beebsc.h"
// ---------- 1. CPU_MHZ 定义 ----------
// Embench 里用 CPU_MHZ * LOCAL_SCALE_FACTOR 控制循环次数。
// 这里给一个默认值，你可以以后按需要用 -DCPU_MHZ=xxx 覆盖。
#ifndef CPU_MHZ
#define CPU_MHZ 1
#endif

// ---------- 2. 每个 benchmark 要实现的接口 ----------

// 这些在各自的 bench 源文件里（比如 mont64.c）已经实现，
// 我们这里只做声明，让编译器知道有这些函数。

// 一次性数据初始化（独立于运行次数）
void initialise_benchmark (void);

// cache 预热，temperature 控制预热程度（你可以在 main.c 决定是否调用）
void warm_caches (int temperature);

// benchmark 入口，本质上是“跑一次基准测试”，返回值通常是错误数
int benchmark (void);

// 校验结果是否正确：返回非 0 表示通过，0 表示失败（或反之，按各 bench 约定）
int verify_benchmark (int res);

// ---------- 3. 板级函数 ----------
// Embench 原生里有板级初始化和触发 GPIO 之类的功能，
// 在 riscv-tests 下你如果暂时不需要，可以提供空实现（见 embench_support.c）。

void initialise_board (void);
void start_trigger (void);
void stop_trigger (void);

#endif /* EMBENCH_SUPPORT_H */
