#include "engine.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

#include <xlsxdocument.h>

#define DOCUMENT_TYPE_FIELD   "document_type"
#define DOCUMENT_NUMBER_FIELD "document_number"
#define FIRST_NAME_FIELD      "first_name"
#define LAST_NAME_FIELD       "last_name"
#define GENDER_FIELD          "gender"
#define DATE_OF_BIRTH_FIELD   "date_of_birth"
#define DATE_OF_EXPIRY_FIELD  "date_of_expiry"
#define NATIONALITY_FIELD     "nationality"
#define ISSUING_COUNTRY_FIELD "issuing_country"
#define OPTIONAL_DATA_FIELD   "optional_data"

Engine::Engine(QObject *parent)
    : QObject{parent}
    , m_docDirty(false)
    , m_serverPort(8000)
{
    m_webServer.route("/", [] {
        return QHttpServerResponse("application/json", R"({"message": "Hello", "status": true})");
    });

    m_webServer.route("/api/v1/configuration", QHttpServerRequest::Method::Get, this, &Engine::sendConfiguration);

    m_webServer.route("/api/v1/barkoder", QHttpServerRequest::Method::Post, [this](const QHttpServerRequest &request, QHttpServerResponder &responder) {
        responder.sendResponse(processMrzData(request));
    });

    startTimer(10000);
}

void Engine::setServerPort(int port)
{
    m_serverPort = (port > 0 ? port : 8000);
}

void Engine::setDocument(QXlsx::Document *doc, const DocumentConfiguration &config)
{
    m_document = doc;
    m_docConfig = config;
    for (m_currentRow = config.startRow; !m_document->read(m_currentRow, config.guideColumn).toString().isEmpty(); m_currentRow++);
}

bool Engine::start()
{
    if (!m_tcpServer.listen(QHostAddress::Any, m_serverPort)) {
        qDebug() << m_tcpServer.errorString();
        return false;
    }

    return m_webServer.bind(&m_tcpServer);
}

void Engine::stop()
{
    m_tcpServer.close();
}

void Engine::timerEvent(QTimerEvent *event)
{
    if (m_document == nullptr || !m_docDirty) return;

    if (m_document->save()) {
        qDebug() << "Changes saved !";
    } else {
        qDebug() << "Changes saving failed, will try again in 10 seconds.";
    }
}

bool Engine::writeData(const QMap<QString, QString> &values)
{
    if (m_document == nullptr) return false;

    // If the document number match the previous one, we just update the last written row
    if (!m_lastDocumentNumber.isEmpty() && m_lastDocumentNumber == values.value(DOCUMENT_NUMBER_FIELD))
        --m_currentRow;

    auto write = [this, &values](const QString &field, int column) {
        if (values.contains(field) && column > 0)
            m_document->write(m_currentRow, column, values.value(field));
    };

    // Writing row number (if applicable)
    if (m_docConfig.numberColumn > 0) {
        const QString row = "=ROW() - " + QString::number(m_docConfig.startRow - 1);
        m_document->write(m_currentRow, m_docConfig.numberColumn, row);
    }

    // Writing data...
    write(DOCUMENT_TYPE_FIELD,     m_docConfig.documentTypeColumn);
    write(DOCUMENT_NUMBER_FIELD,   m_docConfig.documentNumberColumn);
    write(FIRST_NAME_FIELD,        m_docConfig.firstNameColumn);
    write(LAST_NAME_FIELD,         m_docConfig.lastNameColumn);
    write(GENDER_FIELD,            m_docConfig.genderColumn);
    write(DATE_OF_BIRTH_FIELD,     m_docConfig.dateOfBirthColumn);
    write(DATE_OF_EXPIRY_FIELD,    m_docConfig.dateOfExpiryColumn);
    write(NATIONALITY_FIELD,       m_docConfig.nationalityColumn);
    write(ISSUING_COUNTRY_FIELD,   m_docConfig.issuingCountryColumn);
    write(OPTIONAL_DATA_FIELD,     m_docConfig.optionalDataColumn);

    // We prepare for the next row
    ++m_currentRow;

    // Mark as dirty for auto save to work
    m_docDirty = true;

    return true;
}

void Engine::sendConfiguration(QHttpServerResponder &responder)
{
    QJsonObject config;
    if (m_document != nullptr)
        config.insert("file_name", m_document->property("fileName").toString());

    QJsonObject docConfig;
    docConfig.insert("start_row",                m_docConfig.startRow);
    docConfig.insert("guide_column",             m_docConfig.guideColumn);
    docConfig.insert("document_type_column",     m_docConfig.documentTypeColumn);
    docConfig.insert("document_number_column",   m_docConfig.documentNumberColumn);
    docConfig.insert("first_name_column",        m_docConfig.firstNameColumn);
    docConfig.insert("last_name_column",         m_docConfig.lastNameColumn);
    docConfig.insert("gender_column",            m_docConfig.genderColumn);
    docConfig.insert("date_of_birth_column",     m_docConfig.dateOfBirthColumn);
    docConfig.insert("date_of_expiry_column",    m_docConfig.dateOfExpiryColumn);
    docConfig.insert("nationality_column",       m_docConfig.nationalityColumn);
    docConfig.insert("issuing_country_column",   m_docConfig.issuingCountryColumn);
    docConfig.insert("optional_data_column",     m_docConfig.optionalDataColumn);
    config.insert("document_config", docConfig);

    responder.sendResponse(config);
}

QHttpServerResponse Engine::processMrzData(const QHttpServerRequest &request)
{
    const QJsonDocument doc = QJsonDocument::fromJson(request.body());
    const QJsonArray objects = doc.object().value("data").toArray();
    const QJsonObject object = (objects.isEmpty() ? QJsonObject() : objects.first().toObject());

    // We make sure we are processing MRZ
    const QString symbology = object.value("symbology").toString();
    if (symbology != "MRZ") {
        QJsonObject body;
        body.insert("message", "the provided data are not MRZ based");
        body.insert("status", false);
        return QHttpServerResponse(body, QHttpServerResponse::StatusCode::BadRequest);
    }

    const QStringList value = object.value("value").toString().split("\n", Qt::SkipEmptyParts);
    QMap<QString, QString> values;
    for (const QString &current : value) {
        QStringList parts = current.split(": ", Qt::SkipEmptyParts);
        if (parts.size() == 2)
            values.insert(parts.first().trimmed(), parts.last().trimmed().toUpper());
    }

    bool ok = writeData(values);
    if (ok) {
        qDebug() << "Written"
                 << values.value(LAST_NAME_FIELD)
                 << values.value(FIRST_NAME_FIELD)
                 << values.value(OPTIONAL_DATA_FIELD);
    }

    QJsonObject response;
    response.insert("status", ok);
    response.insert("message", ok ? "OK" : "NOK");
    return QHttpServerResponse(response);
}
