#include "fxmanagerwidget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    FXManagerWidget w{nullptr};
    w.show();

    return a.exec();
}
