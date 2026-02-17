#include "memory_manager.h"
#include "logger.h"

static size_t round_up_to_multiple(size_t n, size_t a) {
    // a 必须是 2 的幂通常更好（max_align_t 一般是），但这里用通用写法
    // 防溢出保护：n + (a-1) 可能溢出
    if (a == 0)
        return n;

    size_t rem = n % a;
    if (rem == 0)
        return n;

    size_t add = a - rem;
    if (n > (SIZE_MAX - add)) {
        return 0; // 表示溢出/无法取整
    }
    return n + add;
}

/*
 * 分配一块满足“最大对齐要求”的内存
 *
 * 技巧说明：
 * 1. 使用 alignof(max_align_t) 获取系统最大对齐要求
 * 2. 必须保证 size 是 alignment 的整数倍
 * 3. 返回的内存可以安全存放任何类型
 */
void *safe_malloc(size_t size) {
    assert(size > 0);

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    const size_t alignment = alignof(max_align_t);
    size_t alloc_size = round_up_to_multiple(size, alignment);
    if (alloc_size == 0) {
        fprintf(stderr, "Size overflow when rounding %zu to alignment %zu\n",
                size, alignment);
        return NULL;
    }

    void *ptr = aligned_alloc(alignment, alloc_size);
#else
    void *ptr = malloc(size);
#endif

    if (ptr == NULL) {
        // 实际应用中，可能不希望在分配失败时候停止程序
        // 所以，这里使用断言是为了调试方便
        // 实际在企业中应该根据需求进行错误处理

        // 内存分配函数中多使用 fprintf 而不是单独的日志函数
        // 避免递归依赖（reentrancy）和循环调用风险
        // 如果日志函数涉及
        // malloc，vsnprintf 触发动态分配，日志模块初始化需要分配缓冲区、

        fprintf(stderr, "Memory allocation failed for size %zu.\n", size);
        assert(ptr != NULL);
    }
    return ptr;
}

void *safe_remalloc(void *ptr, size_t newSize) {
    void *newPtr = realloc(ptr, newSize);
    if (!newPtr) {
        log_message(LOG_ERROR, "Failed to reallocate to %zu bytes of memory",
                    newSize);
    }
    return newPtr;
}
void safe_free(void **ptr) {
    if (ptr && *ptr) {
        free(*ptr);
        *ptr = NULL; // 将指针设置为NULL，防止野指针
    } else {
        log_message(LOG_WARNING,
                    "Attempted to free a null or already freed pointer");
    }
}