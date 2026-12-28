#include "lwindow.h"
#include "ltimer.h"
#include "lwindowapplication.h"

// TODO 使用下面的自定义窗体会导致单元测试段错误，因此先不使用
using TimedWindow = LWindow;
using TimedDrawWindow = LWindow;

// class TimedWindow : public LWindow
// {

// public:
//     TimedWindow(int width = 640, int height = 480, unsigned int ms = 1000) : LWindow(width, height),
//                                                                              m_timer(this),
//                                                                              m_time(ms)
//     {
//     }

// protected:
//     void handleTimerEvent(LTimerEvent *e) override
//     {
//         LWindowApplication::quit();
//     }

//     void handleShowEvent(LShowEvent *e) override
//     {
//         LWindow::handleShowEvent(e);
//         m_timer.start(m_time);
//     }

// private:
//     LTimer m_timer;

//     unsigned int m_time = 0;
// };

// class TimedDrawWindow : public LDrawWindow
// {

// public:
//     TimedDrawWindow(unsigned int ms = 1000) : LDrawWindow(),
//                                               m_timer(this),
//                                               m_time(ms)
//     {
//     }

// protected:
//     void handleTimerEvent(LTimerEvent *e) override
//     {
//         LWindowApplication::quit();
//     }

//     void handleShowEvent(LShowEvent *e) override
//     {
//         // LWindow::handleShowEvent(e);
//         m_timer.start(m_time);
//     }

// private:
//     LTimer m_timer;

//     unsigned int m_time = 0;
// };