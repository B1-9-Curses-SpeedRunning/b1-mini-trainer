#include <gtest/gtest.h>
#include "lcheckbox.h"
#include "lwindowapplication.h"
#include "timedwindow.h"
// #include "leventlistener.h"
#include "lmouseevent.h"

/**
 * @test 测试构造函数设置文字。
 * @author 刘鹏江
 */
TEST(LCheckBoxTest, LcheckBoxTest)
{
    LWindowApplication app;
    TimedWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    SUCCEED();
    w.show();
    app.exec();
}

/**
 * @test 测试设置文字。
 * @author 刘鹏江
 */
TEST(LCheckBoxTest, SetTextTest)
{
    LWindowApplication app;
    TimedWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.setText("hello"); // problem
    w.show();
    SUCCEED();
    app.exec();
}


/**
 * @test 测试按钮被点击触发的信号。
 * @author 刘鹏江
 */
int cbtest = 0;
TEST(LCheckBoxTest, MousePressAndReleaseEventTest)
{
    LWindowApplication app;
    LWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.stateChangeSignal.connect([](LCheckBox::CheckState test)
                                { cbtest = test; });
    LEvent enter(LEvent::MouseEnterEvent);
    app.sendEvent(&button1, &enter);
    LMouseEvent mouseEvent(LEvent::MousePressEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button1, &mouseEvent);
    LMouseEvent mouseEvent2(LEvent::MouseReleaseEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button1, &mouseEvent2);
    EXPECT_EQ(cbtest, 2);
}


/**
 * @test 测试设置是否开启三态。
 * @author 刘鹏江
 */
TEST(LCheckBoxTest, SetTristateTest)
{
    LWindowApplication app;
    LWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.setTristate();
    EXPECT_EQ(button1.isTristate(), true);
}

/**
 * @test 测试设置多选框的三态选中状态。
 * @author 刘鹏江
 */
TEST(LCheckBoxTest, SetCheckStateFirstTest)
{
    LWindowApplication app;
    TimedWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.setCheckState(LCheckBox::CheckState::Checked);
    EXPECT_EQ(button1.checkState(), LCheckBox::CheckState::Checked);
    w.show();
    app.exec();
}

/**
 * @test 测试设置多选框的三态选中状态。
 * @author 刘鹏江
 */
TEST(LCheckBoxTest, SetCheckStateSecondTest)
{
    LWindowApplication app;
    TimedWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.setTristate();
    button1.setCheckState(LCheckBox::CheckState::PartiallyChecked);
    EXPECT_EQ(button1.checkState(), LCheckBox::CheckState::PartiallyChecked);
    w.show();
    app.exec();
}

/**
 * @test 测试切换复选框的选中状态。
 * @author 严文宇
 */
TEST(LCheckBoxTest, ToggleTest)
{
    LWindowApplication app;
    LWindow w;
    LComponent *pRoot = w.rootComponent();
    LCheckBox button1(LString("多选"), pRoot);
    button1.setCheckState(LCheckBox::CheckState::Checked);
    button1.toggle();
    EXPECT_EQ(button1.isChecked(), false);
}
