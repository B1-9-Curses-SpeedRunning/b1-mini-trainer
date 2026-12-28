#include <gtest/gtest.h>

#include "lflexlayout.h"

/**
 * @test 测试构造函数。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, ConstructorTest)
{
    LFlexLayout flexLayout;
    EXPECT_EQ(flexLayout.axisDirection(),LFlexLayout::Horizontal);
    EXPECT_EQ(flexLayout.onAxisPolicy(),LFlexLayout::OnAxisCenter);
    EXPECT_EQ(flexLayout.offAxisPolicy(),LFlexLayout::OffAxisCenter);

    LFlexLayout flexLayout1(LFlexLayout::Vertical,LFlexLayout::OnAxisTop,LFlexLayout::OffAxisRight);
    EXPECT_EQ(flexLayout1.axisDirection(),LFlexLayout::Vertical);
    EXPECT_EQ(flexLayout1.onAxisPolicy(),LFlexLayout::OnAxisTop);
    EXPECT_EQ(flexLayout1.offAxisPolicy(),LFlexLayout::OffAxisRight);
}

/**
 * @test 测试设置和获取主轴方向。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, SetAxisDirectionAndAxisDirectionTest)
{
    LFlexLayout flexLayout;
    EXPECT_EQ(flexLayout.axisDirection(),LFlexLayout::Horizontal);
    flexLayout.setAxisDirection(LFlexLayout::Vertical);
    EXPECT_EQ(flexLayout.axisDirection(),LFlexLayout::Vertical);
}

/**
 * @test 测试设置和获取主轴方向元素定位策略。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, SetOnAxisPolicyAndOnAxisPolicyTest)
{
    LFlexLayout flexLayout;
    EXPECT_EQ(flexLayout.onAxisPolicy(),LFlexLayout::OnAxisCenter);
    flexLayout.setOnAxisPolicy(LFlexLayout::OnAxisLeft);
    EXPECT_EQ(flexLayout.onAxisPolicy(),LFlexLayout::OnAxisLeft);

    LFlexLayout flexLayout1(LFlexLayout::Vertical);
    flexLayout1.setOnAxisPolicy(LFlexLayout::OnAxisTop);
    EXPECT_EQ(flexLayout1.onAxisPolicy(),LFlexLayout::OnAxisTop);
    EXPECT_EQ(flexLayout1.onAxisPolicy(),LFlexLayout::OnAxisLeft);
}

/**
 * @test 测试设置和获取副轴方向元素定位策略。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, SetOffAxisPolicyAndOffAxisPolicyTest)
{
    LFlexLayout flexLayout;
    EXPECT_EQ(flexLayout.offAxisPolicy(),LFlexLayout::OffAxisCenter);
    flexLayout.setOffAxisPolicy(LFlexLayout::OffAxisBottom);
    EXPECT_EQ(flexLayout.offAxisPolicy(),LFlexLayout::OffAxisBottom);

    LFlexLayout flexLayout1(LFlexLayout::Vertical);
    flexLayout1.setOffAxisPolicy(LFlexLayout::OffAxisLeft);
    EXPECT_EQ(flexLayout1.offAxisPolicy(),LFlexLayout::OffAxisLeft);
    EXPECT_EQ(flexLayout1.offAxisPolicy(),LFlexLayout::OffAxisTop);
}

/**
 * @test 测试设置和获取内边距。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, SetPaddingAndPaddingTest)
{
    LFlexLayout flexLayout;
    flexLayout.setPadding(-2,-6,-3,-4);
    EXPECT_EQ(flexLayout.paddingBottom(),0);
    EXPECT_EQ(flexLayout.paddingTop(),0);
    EXPECT_EQ(flexLayout.paddingRight(),0);
    EXPECT_EQ(flexLayout.paddingLeft(),0);

    flexLayout.setPadding(1,2,3,4);
    EXPECT_EQ(flexLayout.paddingBottom(),2);
    EXPECT_EQ(flexLayout.paddingTop(),1);
    EXPECT_EQ(flexLayout.paddingRight(),4);
    EXPECT_EQ(flexLayout.paddingLeft(),3);
}

/**
 * @test 测试设置和获取元素间隔。
 * @author 陈海洋
 */
TEST(LFlexLayoutTest, SetSpacingAndSpacingTest)
{
    LFlexLayout flexLayout;
    flexLayout.setSpacing(-2);
    EXPECT_EQ(flexLayout.spacing(),0);

    flexLayout.setSpacing(10);
    EXPECT_EQ(flexLayout.spacing(),10);
}