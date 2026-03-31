#ifndef CONNECTIONDIALOG_H
#define CONNECTIONDIALOG_H

#include <QDialog>

namespace Ui {
class ConnectionDialog;
}

class QNetworkAccessManager;
class QNetworkReply;

class ConnectionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConnectionDialog(QNetworkAccessManager *manager, QWidget *parent = nullptr);
    ~ConnectionDialog();

    QUrl baseUrl() const;

public slots:
    void setServerAddress(const QString &address);
    void initiateConnection();

private slots:
    void processResponse();

private:
    void showError(const QString &str);

    Ui::ConnectionDialog *ui;
    QNetworkAccessManager *man;
    QNetworkReply *reply;
};

#endif // CONNECTIONDIALOG_H
