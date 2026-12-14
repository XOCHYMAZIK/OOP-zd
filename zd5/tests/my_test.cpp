#include <gtest/gtest.h>
#include "hypotenuse_rand.h"
TEST(Hypotenuse, Exact) {
 ASSERT_DOUBLE_EQ(my_lib::usual::hypotenuse(3,4),5);
 EXPECT_DOUBLE_EQ(my_lib::usual::hypotenuse(0,0),0);
 EXPECT_DOUBLE_EQ(my_lib::usual::hypotenuse(6,8),10);
 EXPECT_DOUBLE_EQ(my_lib::usual::hypotenuse(0.0,2.5),2.5);
}
TEST(Hypotenuse, RandomRange) {
 for(int i=0;i<100;++i){ auto h=my_lib::randver::hypotenuse_rand(3,4); EXPECT_GE(h,5); EXPECT_LE(h,15); }
}
