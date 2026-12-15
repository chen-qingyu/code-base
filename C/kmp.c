// KMP 字符串查找。
// 时间复杂度 O(n + m)，额外空间 O(m)。

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 在 text 中查找 pattern 第一次出现的位置，找不到返回 -1。
// 长度显式传入，因此可以搜索含有 '\0' 的文本或内存区间，无需先拷贝成字符串。
ptrdiff_t kmp(const char* text, const char* pattern, size_t n, size_t m)
{
    if (m == 0) // 空模式串在位置 0 处匹配。
    {
        return 0;
    }

    if (n < m)
    {
        return -1;
    }

    if (m == 1) // 单字符模式不需要建表，交给标准库扫描。
    {
        const char* hit = memchr(text, pattern[0], n);
        return hit == NULL ? -1 : hit - text;
    }

    // nextval 是失配后模式串应跳到的位置：-1 表示没有可复用的前缀，文本指针要前进。
    // 记录的是“优化后的 next”：若模式串当前位置与回退位置的字符相同，
    // 回退后再比较一次同样会失配，直接继承回退位置的 nextval 即可。
    ptrdiff_t* nextval = (ptrdiff_t*)malloc(sizeof(ptrdiff_t) * m);
    if (nextval == NULL)
    {
        fprintf(stderr, "kmp: memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    nextval[0] = -1;
    ptrdiff_t i = 0;  // 已计算到的模式串下标
    ptrdiff_t j = -1; // 当前候选前缀的末尾下标
    while (i < (ptrdiff_t)m - 1)
    {
        if (j == -1 || pattern[i] == pattern[j])
        {
            ++i;
            ++j;
            nextval[i] = (pattern[i] != pattern[j]) ? j : nextval[j];
        }
        else
        {
            j = nextval[j];
        }
    }

    ptrdiff_t s = 0; // 文本下标
    ptrdiff_t p = 0; // 模式串下标
    while (s < (ptrdiff_t)n && p < (ptrdiff_t)m)
    {
        if (p == -1 || text[s] == pattern[p])
        {
            ++s;
            ++p;
        }
        else
        {
            p = nextval[p];
        }
    }

    free(nextval);

    return p == (ptrdiff_t)m ? s - p : -1;
}

void test(void)
{
    // 空模式串在位置 0 匹配；模式串比文本长时必然不匹配。
    assert(kmp("", "", 0, 0) == 0);
    assert(kmp("abc", "", 3, 0) == 0);
    assert(kmp("", "a", 0, 1) == -1);
    assert(kmp("abc", "abcd", 3, 4) == -1);

    // 基本匹配与不匹配，覆盖首字符、尾字符和整串。
    assert(kmp("hello", "h", 5, 1) == 0);
    assert(kmp("hello", "o", 5, 1) == 4);
    assert(kmp("hello", "l", 5, 1) == 2);
    assert(kmp("hello", "ll", 5, 2) == 2);
    assert(kmp("hello", "llo", 5, 3) == 2);
    assert(kmp("hello", "hello", 5, 5) == 0);
    assert(kmp("hello", "hi", 5, 2) == -1);
    assert(kmp("hello", "hello!", 5, 6) == -1);

    // 重叠匹配：失配后必须复用已匹配的前缀，而不是从头开始。
    assert(kmp("aaaaa", "aa", 5, 2) == 0);
    assert(kmp("ababababa", "ababa", 9, 5) == 0);
    assert(kmp("abcabcabd", "abcabd", 9, 6) == 3);

    // 朴素算法的最坏情况：一长串 'a' 后接失配字符。
    assert(kmp("aaaaaaaaab", "aaaaab", 10, 6) == 4);

    // 长度显式传入，'\0' 也是普通字符。
    const char text[] = {'a', '\0', 'b', 'c'};
    const char pattern[] = {'b', 'c'};
    assert(kmp(text, pattern, 4, 2) == 2);
}

int main(void)
{
    test();
    printf("Test OK.\n");
    return 0;
}
