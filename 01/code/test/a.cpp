#include <stdlib.h>

void f(void)
{
    int *x = (int *)malloc(10 * sizeof(int));
    x[10] = 0;  // 问题1：数组下标越界（有效索引 0~9）
                 // 问题2：内存没有释放，造成内存泄漏
}

int main(void)
{
    f();
    return 0;
}


