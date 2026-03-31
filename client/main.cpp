#include <QApplication>

#include <QNetworkAccessManager>

#include "connectiondialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QNetworkAccessManager manager;

    ConnectionDialog connection(&manager);
    if (!connection.exec()) {
        return 1;
    }

    MainWindow window(connection.baseUrl(), &manager);
    window.show();

    return app.exec();
}
