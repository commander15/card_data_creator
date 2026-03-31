#ifndef ENGINE_H
#define ENGINE_H

#include <QObject>
#include <QTcpServer>
#include <QHttpServer>

namespace QXlsx {
class Document;
}

struct DocumentConfiguration {
    int startRow = 2;
    int numberColumn = 0;
    int guideColumn = 2;

    int documentTypeColumn     = 0;
    int documentNumberColumn   = 0;
    int firstNameColumn        = 0;
    int lastNameColumn         = 0;
    int genderColumn           = 0;
    int dateOfBirthColumn      = 0;
    int dateOfExpiryColumn     = 0;
    int nationalityColumn      = 0;
    int issuingCountryColumn   = 0;
    int optionalDataColumn     = 0;
};

class Engine : public QObject
{
    Q_OBJECT

public:
    explicit Engine(QObject *parent = nullptr);

    void setServerPort(int port);
    void setDocument(QXlsx::Document *doc, const DocumentConfiguration &config);

    bool start();
    void stop();

protected:
    void timerEvent(QTimerEvent *event) override;

private:
    bool writeData(const QMap<QString, QString> &values);

    void sendConfiguration(QHttpServerResponder &responder);
    QHttpServerResponse processMrzData(const QHttpServerRequest &request);

    int m_currentRow = 2;
    QString m_lastDocumentNumber;

    QXlsx::Document *m_document = nullptr;
    DocumentConfiguration m_docConfig;
    bool m_docDirty;

    int m_serverPort;
    QTcpServer m_tcpServer;
    QHttpServer m_webServer;
};

#endif // ENGINE_H
