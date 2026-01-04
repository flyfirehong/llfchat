#include "widget.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFile qss(":/styles/stylesheet.qss");
    if(qss.open(QFile::ReadOnly)){
        qDebug("Open qss successed");
        QString style = QLatin1String(qss.readAll());
        qDebug()<<style;
        a.setStyleSheet(style);
        qss.close();
    }else{
        qDebug("Open qss failed");
    }
    Widget w;
    w.show();
    return a.exec();
}
