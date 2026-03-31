#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QApplication>

#include <QNetworkRequest>
#include <QNetworkReply>
#include <QNetworkAccessManager>

MainWindow::MainWindow(const QUrl &baseUrl, QNetworkAccessManager *manager, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , baseUrl(baseUrl)
    , man(manager)
{
    ui->setupUi(this);

    connect(ui->mrzButton, &QAbstractButton::clicked, this, &MainWindow::openMrzForm);
    connect(ui->exitButton, &QAbstractButton::clicked, qApp, &QApplication::quit);

    connect(ui->mrzSendButton, &QAbstractButton::clicked, this, &MainWindow::sendMrzData);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openMrzForm()
{
    ui->stackedWidget->setCurrentWidget(ui->mrzPage);
}

void MainWindow::sendMrzData()
{
    QUrl url = baseUrl;
    url.setPath(url.path() + "/api/v1/barkoder");

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    const QByteArray data = ui->mrzForm->rawData();

    QNetworkReply *reply = man->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [reply, this] {
        if (reply->error() != QNetworkReply::NoError) {
            ui->statusBar->showMessage(reply->errorString(), 5);
        } else {
            ui->mrzForm->setFocus();
        }
        reply->deleteLater();
    });
}
