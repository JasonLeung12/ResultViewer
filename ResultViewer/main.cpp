#include <QApplication>
#include "MainWindow.h"
#include <Quarter/Quarter.h>
//这里引用了Quarter库，其作用是将Coin3D集成到Qt中
//coin3D仅仅提供的是三维场景的渲染能力

int main(int argc, char** argv)
{
    QApplication a(argc, argv);
    a.setApplicationName("ResultViewer");
    a.setOrganizationName("HsCAE");
    SIM::Coin3D::Quarter::Quarter::init();
    int ret = 0;
    {
        ResultViewer::MainWindow w;
        w.show();
        ret = a.exec();
    }
    SIM::Coin3D::Quarter::Quarter::clean();
    return ret;
}