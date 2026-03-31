#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUrl>

namespace Ui {
class MainWindow;
}

class QNetworkAccessManager;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QUrl &baseUrl, QNetworkAccessManager *manager, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openMrzForm();
    void sendMrzData();

private:
    Ui::MainWindow *ui;
    QUrl baseUrl;
    QNetworkAccessManager *man;
};

#endif // MAINWINDOW_H
