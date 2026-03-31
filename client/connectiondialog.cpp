#include "connectiondialog.h"
#include "ui_connectiondialog.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>

#include <QTimer>

ConnectionDialog::ConnectionDialog(QNetworkAccessManager *manager, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ConnectionDialog)
    , man(manager)
    , reply(nullptr)
{
    ui->setupUi(this);

    connect(ui->connectButton, &QAbstractButton::clicked, this, &ConnectionDialog::initiateConnection);

    setFocusProxy(ui->serverAddressInput);
}

ConnectionDialog::~ConnectionDialog()
{
    delete ui;
}

QUrl ConnectionDialog::baseUrl() const
{
    return QUrl::fromUserInput(ui->serverAddressInput->text());
}

void ConnectionDialog::setServerAddress(const QString &address)
{
    ui->serverAddressInput->setText(address);
}

void ConnectionDialog::initiateConnection()
{
    ui->stackedWidget->setCurrentWidget(ui->progressPage);

    QUrl url = QUrl::fromUserInput(ui->serverAddressInput->text());
    QString path = url.path();
    if (!path.endsWith("/"))
        path.append("/");
    path.append("api/v1/configuration");
    url.setPath(path);

    QNetworkRequest request(url);

    reply = man->get(request);
    connect(reply, &QNetworkReply::finished, this, &ConnectionDialog::processResponse);
    connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
}

void ConnectionDialog::processResponse()
{
    if (reply->error() != QNetworkReply::NoError) {
        showError(reply->errorString());
        reply = nullptr;
        return;
    }

    accept();
    reply = nullptr;
}

void ConnectionDialog::showError(const QString &str)
{
    ui->errorOutput->setPlainText(str);
    ui->stackedWidget->setCurrentWidget(ui->errorPage);

    QTimer::singleShot(5000, this, [this] {
        ui->stackedWidget->setCurrentWidget(ui->initialPage);
    });
}
