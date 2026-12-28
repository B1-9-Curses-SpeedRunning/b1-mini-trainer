#include <gtest/gtest.h>

#include "lfont.h"
#include "lexception.h"

/**
 * @test 测试设置文字的大小。
 * @author 严文宇
 */
TEST(LFontTest, SetFontSizeTest)
{
    LFont font;
    font.setSize(16);
    EXPECT_EQ(font.size(), 16);
    EXPECT_THROW(font.setSize(-1), LException);
}
