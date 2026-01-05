#include <gtest/gtest.h>
#include "../program/swap.h"
TEST(Swap,swapfuction){
    Swap swap;
    int a = 2, b = 3;
    swap.swap_f(a,b);
    EXPECT_EQ(a,3);
    EXPECT_EQ(b,2);
}
TEST(Swap,swap){
    int a = 5, b = 6;
    Swap swap(a,b);
    EXPECT_EQ(a,6);
    EXPECT_EQ(b,5);
}

