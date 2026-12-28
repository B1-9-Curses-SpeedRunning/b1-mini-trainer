#include <gtest/gtest.h>

#include "timedwindow.h"
#include "ltextfield.h"
#include "lwindowapplication.h"
#include "lbutton.h"
// #include "leventlistener.h"
// #include "lcomponentevent.h"
#include "levent.h"
#include "lmouseevent.h"
#include "lkeyevent.h"
#include "lwindow.h"

/**
 * @test 测试构造函数。
 * @author 陈海洋
 */
TEST(LTextFieldTest, ConstructorTest)
{
    LWindowApplication app;
    LWindow window;
    window.setTitle("ConstructorTest");
    LComponent *pRoot = window.rootComponent();
    LTextField text1("c阿斯AD这23是一个+《标签", pRoot);
    EXPECT_EQ(text1.text(), "c阿斯AD这23是一个+《标签");
    LTextField text2("", pRoot);
    EXPECT_EQ(text2.text(), "");
    LTextField text3(pRoot);
    EXPECT_EQ(text3.text(), "");
}

/**
 * @test 测试设置和获取单行文本框里的文本。
 * @author 陈海洋
 */
TEST(LTextFieldTest, SetTextAndGetTextTest)
{
    LWindowApplication app;
    LWindow window;
    window.setTitle("SetTextAndGetTextTest");
    LComponent *pRoot = window.rootComponent();
    LTextField textfield(pRoot);
    textfield.setText("#$%^&+<><<");
    EXPECT_EQ(textfield.text(), "#$%^&+<><<");
    textfield.setText("ptrnull");
    EXPECT_EQ(textfield.text(), "ptrnull");
    textfield.setText("");
    EXPECT_EQ(textfield.text(), "");
}

/**
 * @test 测试单行文本框被按下。
 * @author 陈海洋
 */
TEST(LTextFieldTest, LTextFieldPressTest)
{
    class TestWindow03 : public TimedWindow
    {
    public:
        TestWindow03() : TimedWindow()
        {
            m_pTextField = new LTextField(m_pRootComponent);
        }
        void returnKeyPressed()
        {
            this->m_pTextField->setText("return key is pressed");
        }

    protected:
        void handleShowEvent(LEvent *e) override
        {
            TimedWindow::handleShowEvent(e);
            m_pTextField->returnPressSignal.connect(this, &TestWindow03::returnKeyPressed);
            m_pTextField->returnPressSignal.emit();
            EXPECT_EQ(m_pTextField->text(), "return key is pressed");
        };

    private:
        LTextField *m_pTextField = nullptr;
    };
    LWindowApplication app;
    TestWindow03 window;
    window.setTitle("LTextFieldPressTest");
    window.show();
    app.exec();
}

/**
 * @test 测试单行文本框事件处理。
 * @author 陈海洋
 */
TEST(LTextFieldTest, LTextFieldEventTest)
{
    class TestWindow04 : public TimedWindow
    {
    public:
        TestWindow04() : TimedWindow()
        {
            m_pTextField = new LTextField("fewfewfew", m_pRootComponent);
        }

    protected:
        void handleShowEvent(LEvent *e) override
        {
            TimedWindow::handleShowEvent(e);
            m_pTextField->setCaretPosition(2);
            LEvent focusEvent = LEvent(LEvent::FocusInEvent);
            LWindowApplication::sendEvent(m_pTextField, &focusEvent);
            LMouseEvent mouseEvent(LEvent::MousePressEvent, Lark::Mouse_LeftButton, 10, 10);
            LWindowApplication::sendEvent(m_pTextField, &mouseEvent);
            EXPECT_EQ(!m_pTextField->isReadOnly(), true);
            LKeyEvent keyEvent6(LEvent::KeyPressEvent, Lark::Key_Left);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent6);
            EXPECT_EQ(m_pTextField->caretPosition(), 0);
            LKeyEvent keyEvent7(LEvent::KeyPressEvent, Lark::Key_Right);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent7);
            EXPECT_EQ(m_pTextField->caretPosition(), 1);
            LKeyEvent keyEvent2(LEvent::KeyPressEvent, Lark::Key_BackSpace);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent2);
            LKeyEvent keyEvent(LEvent::KeyPressEvent, Lark::Key_Return);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent);
            LKeyEvent keyEvent3(LEvent::KeyPressEvent, Lark::Key_Delete);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent3);
            LKeyEvent keyEvent4(LEvent::KeyPressEvent, Lark::Key_Home);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent4);
            LKeyEvent keyEvent5(LEvent::KeyPressEvent, Lark::Key_End);
            LWindowApplication::sendEvent(m_pTextField, &keyEvent5);
        }

    private:
        LTextField *m_pTextField = nullptr;
    };
    LWindowApplication app;
    TestWindow04 window;
    window.setTitle("LTextFieldEventTest");
    window.show();
    app.exec();
}

/**
 * @test 测试设置和获取可编辑性。
 * @author 陈海洋
 */
TEST(LTextFieldTest, SetEditableAndIsEditableTest)
{
    LWindowApplication app;
    TimedWindow window;
    window.setTitle("SetEditableAndIsEditableTest");
    LComponent *pRoot = window.rootComponent();
    LTextField textField("you can't change this", pRoot);
    textField.setReadOnly(true);
    EXPECT_EQ(!textField.isReadOnly(), false);
    window.show();
    app.exec();
}

/**
 * @test 测试清除单行文本框内容。
 * @author 陈海洋
 */
TEST(LTextFieldTest, ClearTest)
{
    LWindowApplication app;
    TimedWindow window;
    window.setTitle("ClearTest");
    LComponent *pRoot = window.rootComponent();
    LTextField textField("test", pRoot);
    EXPECT_EQ(textField.text(), "test");
    textField.clear();
    EXPECT_EQ(textField.text(), "");
    window.show();
    app.exec();
}

/**
 * @test 测试设置和获取插入符号位置。
 * @author 陈海洋
 */
TEST(LTextFieldTest, SetAndGetCaretPositionTest)
{
    LWindowApplication app;
    TimedWindow window;
    window.setTitle("SetAndGetCaretPositionTest");
    LComponent *pRoot = window.rootComponent();
    LTextField textField("test", pRoot);
    textField.setCaretPosition(2);
    EXPECT_EQ(textField.caretPosition(), 2);
    window.show();
    app.exec();
}

// /**
//  * @test 测试添加和移除文本编辑器。
//  * @author 陈海洋
//  */
// TEST(LTextFieldTest, AddAndRemoveTextListenerTest)
// {
//     class RepeaterComp : public LTextField, public LTextListener
//     {
//     public:
//         RepeaterComp(LComponent *parent) : LTextField(parent) {}
//         void textValueChanged(LTextEvent *e) override
//         {
//             setText(e->getText());
//         }
//     };
//     LWindowApplication app;
//     TimedWindow window;
//     window.setTitle("AddAndRemoveTextListenerTest");
//     LComponent *pRoot = window.rootComponent();
//     LTextField note("在上方的文本框中输入，下方文本框相应改变", pRoot);
//     note.setGeometry(450, 200, 330, 30);
//     LTextField textField("test", pRoot);
//     textField.setGeometry(140, 100, 200, 30);
//     // 创建一个用于重复的单行文本框，用于测试类Java的组件事件处理机制（即接口回调的方式）
//     RepeaterComp repComp(pRoot);
//     repComp.setGeometry(140, 165, 200, 30);
//     repComp.show();
//     textField.removeTextListener(nullptr);
//     textField.addTextListener(&repComp); // 添加事件监听器
//     textField.setText("new string");
//     EXPECT_EQ(repComp.text(),"new string");
//     window.show();
//     app.exec();
// }
