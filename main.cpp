#include "./Processor.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Processor p;
    p.execute();
    return QApplication::exec();
}
