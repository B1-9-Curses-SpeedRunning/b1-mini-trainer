#include <gtest/gtest.h>
#include "lwindowapplication.h"
#include "timedwindow.h"
#include "ldropdown.h"
#include "lmouseevent.h"

/**
 * @test 测试构造函数。
 * @author 杨志豪
 */
TEST(LDropdownTest, LDropdownTest)
{
    LWindowApplication app;
    TimedWindow w;
    LDropdown dropdown1(w.rootComponent());
    LStringList ddi = {"hello"};
    LDropdown dropdown2(ddi, w.rootComponent());
    w.show();
    app.exec();
}


/**
 * @test 测试获取当前总共的项目数。
 * @author 杨志豪
 */
TEST(LDropdownTest, CountTest)
{
    LWindowApplication app;
    LWindow w;
    LDropdown dropdown(w.rootComponent());
    dropdown.addItem("山东");
    dropdown.addItem("四川");
    dropdown.addItem("广州");
    dropdown.addItem("北京");
    dropdown.addItem("深圳");
    EXPECT_EQ(dropdown.itemCount(), 5);
}


// /**
//  * @test 测试设置指定序号的项目的图标。
//  * @author 杨志豪
//  */
// TEST(LDropdownTest, SetItemIconTest)
// {
//     LWindowApplication app;
//     LWindow w;
//     LDropdown dropdown(w.rootComponent());
//     dropdown.appendItem("山东");
//     dropdown.appendItem("山西");
//     EXPECT_THROW(dropdown.setItemIcon(0, LPixmap(app.execDirPath().append("/images/icon.png"))), LException);//图标过大
//     EXPECT_THROW(dropdown.setItemIcon(-5, LPixmap(app.execDirPath().append("/images/icon.png"))), LException);//索引越界
//     EXPECT_THROW(dropdown.itemIcon(-5), LException);//索引越界
// }


// /**
//  * @test 测试设置当前选中序号的项目的序号。
//  * @author 杨志豪
//  */
// TEST(LDropdownTest, SetCurrentIndexTest)
// {
//     LWindowApplication app;
//     TimedWindow w;
//     LDropdown dropdown(w.rootComponent());
//     dropdown.appendItem("山东");
//     dropdown.appendItem("四川四川四川四川");
//     LPixmap icon1(app.execDirPath().append("/images/1.png"));
//     dropdown.setItemIcon(1,icon1);
//     EXPECT_EQ(dropdown.currentIndex(), -1);
//     dropdown.setCurrentIndex(1);
//     EXPECT_EQ(dropdown.currentIndex(),1);
//     w.show();
//     app.exec();
// }


// /**
//  * @test 测试向下拉列表添加项目。
//  * @author 杨志豪
//  */
// TEST(LDropdownTest, AddItemTest)
// {
//     LWindowApplication app;
//     TimedWindow w;
//     LDropdown dropdown(w.rootComponent());

//     dropdown.appendItem("山东");

//     LDropDownItem testPic("");
//     testPic.setIcon(LPixmap(app.execDirPath().append("/images/fileicon.png")));

//     LDropDownItem testAll("山东", LPixmap(app.execDirPath().append("/images/fileicon.png")),LVariant("广西"));

//     dropdown.appendItem("武汉", LPixmap(app.execDirPath().append("/images/fileicon.png")),LVariant("四川"));
//     w.show();
//     app.exec();
// }

// /**
//  * @test 测试向下拉列表插入项目。
//  * @author 杨志豪
//  */
// TEST(LDropdownTest, InsertItemTest)
// {
//     LWindowApplication app;
//     LWindow w;
//     LDropdown dropdown(w.rootComponent());
//     dropdown.appendItem("山东");
//     dropdown.appendItem("河北");
//     dropdown.appendItem("四川");
//     dropdown.insertItem(0, "西藏");
//     EXPECT_THROW(dropdown.insertItem(-5,"黑龙江"), LException);//索引越界
//     EXPECT_EQ(dropdown.findText("西藏"), 0);
//     dropdown.insertItem(1, "武汉", LPixmap(app.execDirPath().append("/images/fileicon.png")), LVariant());
//     EXPECT_THROW(dropdown.insertItem(-4, "广东", LPixmap(app.execDirPath().append("/images/fileicon.png")), LVariant()), LException);//索引越界
// }


// /**
//  * @test 测试鼠标释放事件处理。
//  * @author 杨志豪
//  */
// TEST(LDropdownTest, HandleMouseReleaseEventTest)
// {
//     class TestWindow : public TimedWindow
//     {
//         public:
//         TestWindow ():TimedWindow(),dropdown(this->rootComponent())
//         {
//             dropdown.appendItem("第一项");
//             dropdown.appendItem("第二项");
//             dropdown.appendItem("第三项");
//             dropdown.appendItem("第四项");
//             dropdown.appendItem("第五项");
//             dropdown.appendItem("第六项");
//             LPixmap icon1(app->execDirPath().append("/images/1.png"));
//             dropdown.setItemIcon(1,icon1);
//         }
//         LDropdown dropdown;
//         LWindowApplication *app;
//         void application(LWindowApplication *lApp){app=lApp;}
//         void handleTimerEvent(LTimerEvent *e)
//         {
//             dropdown.showDrop();
//             LEvent enter(LEvent::MouseEnterEvent);
//             app->sendEvent(&dropdown, &enter);
//             LMouseEvent mouse1(LEvent::MousePressEvent, Lark::Mouse_LeftButton, 95, 20);
//             app->sendEvent(&dropdown, &mouse1);
//             LMouseEvent mouse2(LEvent::MouseReleaseEvent, Lark::Mouse_LeftButton, 95, 20);
//             app->sendEvent(&dropdown, &mouse2);
//             LApplication::quit();
//         }
//     };
//     LWindowApplication app;
//     TestWindow w;
//     w.application(&app);
//     w.show();
//     app.exec();
// }
