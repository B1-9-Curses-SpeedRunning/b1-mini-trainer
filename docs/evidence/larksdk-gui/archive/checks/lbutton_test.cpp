#include <gtest/gtest.h>

#include "timedwindow.h"
#include "lmenu.h"
#include "lactionitem.h"
#include "lwindowapplication.h"
#include "lbutton.h"
// #include "lcomponentevent.h"
// #include "leventlistener.h"
#include "lmouseevent.h"
#include "lkeyevent.h"

/**
 * @test 测试构造函数设置文字。
 * @author 陈海洋
 */
TEST(LButtonTest, ConstructorFirstTest)
{
    LWindowApplication app;
    TimedWindow window;
    window.setTitle("ConstructorFirstTest");
    window.setGeometry(0, 0, 500, 400);
    LComponent *pRoot = window.rootComponent();
    LButton button("", pRoot);
    button.setSize(200, 100);
    EXPECT_EQ(button.text(), "");

    LButton button1("qwer1234!@#$", pRoot);
    button1.setPosition(250, 0);
    button1.setSize(200, 100);
    EXPECT_EQ(button1.text(), "qwer1234!@#$");
    LButton button2("%+++{}", pRoot);
    button2.setPosition(0, 150);
    button2.setSize(200, 100);
    EXPECT_EQ(button2.text(), "%+++{}");

    LButton button3("中文", pRoot);
    button3.setPosition(250, 150);
    button3.setSize(200, 100);
    EXPECT_EQ(button3.text(), "中文");
    window.show();
    app.exec();
}

/**
 * @test 测试构造函数设置文字。
 * @author 陈海洋
 */
TEST(LButtonTest, ConstructorSecondTest)
{
    LWindowApplication app;
    TimedWindow window;
    window.setTitle("ConstructorSecondTest");
    window.setGeometry(0, 0, 500, 400);
    LComponent *pRoot = window.rootComponent();
    LButton button("int", pRoot);
    button.setPosition(0, 0);
    button.setSize(200, 100);
    EXPECT_EQ(button.text(), "int");
    LButton button1("TEst_", pRoot);
    button1.setPosition(250, 0);
    button1.setSize(200, 100);
    EXPECT_EQ(button1.text(), "TEst_");
    LButton button2("", pRoot);
    button2.setPosition(0, 150);
    button2.setSize(200, 100);
    EXPECT_EQ(button2.text(), "");
    LButton button3("123435345", pRoot);
    button3.setPosition(250, 150);
    button3.setSize(200, 100);
    EXPECT_EQ(button3.text(), "123435345");
    LButton button4("测试(test)", pRoot);
    button3.setPosition(0, 300);
    button3.setSize(200, 100);
    EXPECT_EQ(button4.text(), "测试(test)");
    window.show();
    app.exec();
}

// /**
//  * @test 测试按钮构造函数显示图片和文字。
//  * @author 陈海洋
//  */
// TEST(LButtonTest, ConstructorThirdTest)
// {
//     LWindowApplication app;
//     TimedWindow window;
//     window.setTitle("ConstructorThirdTest");
//     window.setGeometry(0, 0, 500, 400);
//     LComponent *pRoot = window.rootComponent();
//     LButton button1(LPixmap(app.execDirPath().append("/images/icon.png")), "中文", pRoot);
//     button1.setPosition(0, 0);
//     button1.setSize(200, 100);
//     EXPECT_EQ(button1.text(), "中文");
//     LButton button2(LPixmap(app.execDirPath().append("/images/icon.png")), "%+++{}", pRoot);
//     button2.setPosition(250, 0);
//     button2.setSize(200, 100);
//     EXPECT_EQ(button2.text(), "%+++{}");
//     LButton button3(LPixmap(app.execDirPath().append("/images/icon.png")), "中文qwer1234", pRoot);
//     button3.setPosition(0, 130);
//     button3.setSize(200, 100);
//     EXPECT_EQ(button3.text(), "中文qwer1234");
//     LButton button4(LPixmap(app.execDirPath().append("/images/icon.png")), "", pRoot);
//     button4.setPosition(250, 130);
//     button4.setSize(200, 100);
//     EXPECT_EQ(button4.text(), "");
//     window.show();
//     app.exec();
// }

/**
 * @test 测试按钮设置和获取左上角坐标。
 * @author 陈海洋
 */
TEST(LButtonTest, setPositionAndLocationTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试(test)", pRoot);
    button.setPosition(400, 300);
    EXPECT_EQ(button.x(), 400);
    EXPECT_EQ(button.y(), 300);
}

/**
 * @test 测试设置和获取按钮尺寸。
 * @author 陈海洋
 */
TEST(LButtonTest, SetSizeAndSizeTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试(test)", pRoot);
    button.setSize(400, 300);
    EXPECT_EQ(button.width(), 400);
    EXPECT_EQ(button.height(), 300);
}

/**
 * @test 测试设置和获取按钮文本。
 * @author 陈海洋
 */
TEST(LButtonTest, SetTextAndTextFirstTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    button.setText("中国人不骗中国人");
    EXPECT_EQ(button.text(), "中国人不骗中国人");
    button.setText("超大文本");
    EXPECT_EQ(button.text(), "超大文本");
    button.setText("double");
    EXPECT_EQ(button.text(), "double");
    button.setText("");
    EXPECT_EQ(button.text(), "");
    button.setText("++++%……&*");
    EXPECT_EQ(button.text(), "++++%……&*");
    button.setText("测试（Test）123+++{}");
    EXPECT_EQ(button.text(), "测试（Test）123+++{}");
    button.setText("aa.png");
    EXPECT_EQ(button.text(), "aa.png");
}

// /**
//  * @test 测试设置和获取带图片按钮文本。
//  * @author 陈海洋
//  */
// TEST(LButtonTest, SetTextAndTextSecondTest)
// {
//     LWindowApplication app;
//     LWindow window;
//     LComponent *pRoot = window.rootComponent();
//     LButton button(LPixmap(app.execDirPath().append("/images/icon.png")), "测试", pRoot);
//     EXPECT_EQ(button.text(), "测试");
//     button.setText("hahah");
//     EXPECT_EQ(button.text(), "hahah");
// }

// /**
//  * @test 测试设置和获取图片按钮关联的弹出项。
//  * @author 陈海洋
//  */
// TEST(LButtonTest, SetMenuFirstTest)
// {
//     LWindowApplication app;
//     TimedWindow window;
//     LComponent *pRoot = window.rootComponent();
//     window.setTitle("SetMenuFirstTest");
//     window.setGeometry(110, 100, 500, 400);
//     LButton button(LPixmap(app.execDirPath().append("/images/icon.png")), "菜单", pRoot);
//     LMenu *pMenu = new LMenu();
//     pMenu->addItem("菜单项1");
//     pMenu->addSeparator();
//     pMenu->addItem("菜单项2");
//     button.setMenu(pMenu);
//     EXPECT_EQ(button.menu(), pMenu);
//     window.show();
//     button.click();
//     app.exec();
// }

/**
 * @test 测试设置和获取文字按钮关联的弹出项。
 * @author 陈海洋
 */
TEST(LButtonTest, SetMenuSecondTest)
{
    LWindowApplication app;
    TimedWindow window;
    LComponent *pRoot = window.rootComponent();
    window.setTitle("SetMenuSecondTest");
    window.setGeometry(110, 100, 500, 400);
    LButton button("菜单", pRoot);
    LMenu *pMenu = new LMenu();
    pMenu->addAction("菜单项1");
    pMenu->addSeparator();
    pMenu->addAction("菜单项2");
    button.setMenu(pMenu);
    EXPECT_EQ(button.menu(), pMenu);
    window.show();
    LEvent enter(LEvent::MouseEnterEvent);
    app.sendEvent(&button, &enter);
    LMouseEvent release(LEvent::MouseReleaseEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &release);
    app.exec();
}


/**
 * @test 测试鼠标按键按下事件。
 * @author 陈海洋
 */
TEST(LButtonTest, HandleMouseDownEventTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    EXPECT_EQ(button.isActivated(), false);
    LMouseEvent mouseEvent(LEvent::MousePressEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &mouseEvent);
    EXPECT_EQ(button.isActivated(), true);
}

/**
 * @test 测试鼠标按键释放事件。
 * @author 陈海洋
 */
TEST(LButtonTest, HandleMouseUpEventTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    LMouseEvent press(LEvent::MousePressEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &press);
    LMouseEvent mouseEvent(LEvent::MouseReleaseEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &mouseEvent);
    EXPECT_EQ(button.isActivated(), false);
}

/**
 * @test 测试鼠标进入事件。
 * @author 陈海洋
 */
bool falg = false;
TEST(LButtonTest, HandleMouseEnterEvent)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    button.pressSignal.connect([]()
                               { falg = true; });
    LMouseEvent press(LEvent::MousePressEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &press);
    LEvent mouseEvent(LEvent::MouseEnterEvent);
    app.sendEvent(&button, &mouseEvent);
    std::cout << falg << std::endl;
    EXPECT_TRUE(falg);
}

/**
 * @test 测试鼠标离开事件。
 * @author 陈海洋
 */
bool falg1 = false;
TEST(LButtonTest, handleMouseExitEvent)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    button.releaseSignal.connect([]()
                                 { falg1 = true; });
    LMouseEvent press(LEvent::MousePressEvent, Lark::Mouse_LeftButton, Lark::Modifier_None, 1, 1);
    app.sendEvent(&button, &press);
    LEvent mouseEvent(LEvent::MouseLeaveEvent);
    app.sendEvent(&button, &mouseEvent);
    EXPECT_TRUE(falg1);
}

// /**
//  * @test 测试添加和移除动作监听器。
//  * @author 陈海洋
//  */
// TEST(LButtonTest, AddAndRemoveActionListenerTest)
// {
//     class ActionListener : public LActionListener
//     {
//     public:
//         void actionPerformed(LActionEvent *e) override
//         {
//             // 如果移除了监听器进入了该判断测试失败
//             if (clickFlag)
//             {
//                 FAIL();
//             }
//             else
//             {
//                 SUCCEED();
//             }
//             clickFlag = true;
//         }
//         bool clickFlag = false;
//     };
//     LWindowApplication app;
//     LWindow window;
//     LComponent *pRoot = window.rootComponent();
//     LButton button("测试", pRoot);
//     ActionListener listener;
//     button.addActionListener(&listener);
//     button.click();
//     button.removeActionListener(&listener);
//     button.click();
// }

/**
 * @test 测试按下空格键事件处理。
 * @author 陈海洋
 */
bool falg2 = false;
TEST(LButtonTest, HandleKeyPressEventTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    button.clickSignal.connect([]()
                               { falg2 = true; });
    LKeyEvent keyEvent1(LEvent::KeyPressEvent, Lark::Key_Space);
    app.sendEvent(&button, &keyEvent1);
    EXPECT_EQ(falg2, true);
}

/**
 * @test 测试按下空格外的其他键事件处理。
 * @author 陈海洋
 */
TEST(LButtonTest, HandleKeyPressEventSecondTest)
{
    LWindowApplication app;
    LWindow window;
    LComponent *pRoot = window.rootComponent();
    LButton button("测试", pRoot);
    auto func = []() -> void
    {
        FAIL();
    };
    button.clickSignal.connect(func);
    LKeyEvent keyEvent2(LEvent::KeyPressEvent, Lark::Key_BackSpace);
    app.sendEvent(&button, &keyEvent2);
}
