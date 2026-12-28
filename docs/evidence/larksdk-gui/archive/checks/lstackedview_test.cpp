#include <gtest/gtest.h>

#include "lstackedview.h"
#include "lwindowapplication.h"
#include "lwindow.h"
#include "timedwindow.h"
#include "lbutton.h"
#include "llabel.h"
#include "lmouseevent.h"
/* START Test Cases */

/**
 * @test 测试构造函数
 * @author 陈海洋
 */
TEST(LStackedViewTest, LStackedViewTest)
{
	LWindowApplication app;
	TimedWindow window;
	LStackedView tab(window.rootComponent());
	window.show();
	app.exec();
	SUCCEED();
}

/**
 * @test 测试添加子组件
 * @author 陈海洋
 */
TEST(LStackedViewTest, AddPageTest)
{
	LWindowApplication app;
	TimedWindow window;
	LStackedView *pStacked = nullptr;
	pStacked = new LStackedView(window.rootComponent());
	pStacked->setGeometry(10, 10, 400, 300);
	pStacked->setColor(LPalette::GeneralBase, LColor(0xeeeeee));

	LComponent *c1 = new LComponent(pStacked);
	c1->setColor(LPalette::GeneralBase, LColor(0xeecccc));
	c1->setSize(100, 100);
	pStacked->addPage(c1);

	LComponent c2(pStacked);
	c2.setColor(LPalette::GeneralBase, LColor(0xddcccc));
	c2.setSize(200, 200);
	LLabel label3("蜜雪冰城甜蜜蜜", &c2);
	pStacked->addPage(&c2);

	LComponent c3(pStacked);
	c3.setColor(LPalette::GeneralBase, LColor(0xcccccc));
	c3.setSize(300, 300);
	pStacked->addPage(&c3);

	LButton c4("", pStacked);
	c4.setSize(100, 100);
	pStacked->addPage(&c4);

	window.show();
	app.exec();
}

/**
 * @test 测试返回页面数量。
 * @author 陈海洋
 */
TEST(LStackedViewTest, PageCountTest)
{
	LWindowApplication app;
	TimedWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	EXPECT_EQ(tv.pageCount(), 1);
}

/**
 * @test 测试返回当前页面。
 * @author 陈海洋
 */
TEST(LStackedViewTest, CurrentIndexTest)
{
	LWindowApplication app;
	LWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	EXPECT_EQ(tv.currentIndex(), 0);
}

/**
 * @test 测试返回指定索引位置的页面。
 * @author 陈海洋
 */
TEST(LStackedViewTest, PageTest)
{
	LWindowApplication app;
	LWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	EXPECT_EQ(tv.page(0), &bt1);
	EXPECT_THROW(tv.page(-1), LException);
}

/**
 * @test 测试返回当前页面。
 * @author 陈海洋
 */
TEST(LStackedViewTest, CurrentPageTest)
{
	LWindowApplication app;
	LWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	EXPECT_EQ(tv.currentPage(), &bt1);
}

/**
 * @test 测试设置指定索引位置的页面为当前显示页面
 * @author 陈海洋
 */
TEST(LStackedViewTest, SetCurrentIndexTest)
{
	LWindowApplication app;
	LWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	LButton bt2("");
	tv.addPage(&bt2);
	tv.setCurrentIndex(1);
	EXPECT_EQ(tv.currentIndex(), 1);
}

/**
 * @test 测试切换到下一页。
 * @author 陈海洋
 */
TEST(LStackedViewTest, NextPageTest)
{
	LWindowApplication app;
	TimedWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	LButton bt2("");
	tv.addPage(&bt2);
	tv.nextPage();
	window.show();
	app.exec();
}

/**
 * @test 测试切换到上一页。
 * @author 陈海洋
 */
TEST(LStackedViewTest, PreviousPageTest)
{
	LWindowApplication app;
	TimedWindow window;
	LStackedView tv(window.rootComponent());
	LButton bt1("");
	tv.addPage(&bt1);
	LButton bt2("");
	tv.addPage(&bt2);
	tv.setCurrentIndex(1);
	tv.previousPage();
	EXPECT_EQ(tv.currentIndex(), 0);
	window.show();
	app.exec();
}