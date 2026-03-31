#include "mrzform.h"
#include "ui_mrzform.h"

#include <QJsonArray>
#include <QJsonDocument>

MrzForm::MrzForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MrzForm)
{
    ui->setupUi(this);

    setFocusProxy(ui->documentNumberInput);
}

MrzForm::~MrzForm()
{
    delete ui;
}

QJsonObject MrzForm::data() const
{
    QJsonObject object;
    object.insert("document_type", "National ID");
    object.insert("first_name", ui->firstNameInput->text());
    object.insert("last_name", ui->lastNameInput->text());
    object.insert("nationality", "Cameroonian");
    object.insert("gender", ui->genreMaleButton->isChecked() ? "M" : "F");
    object.insert("date_of_birth", ui->birthDateInput->date().toString("yyyy-MM-dd"));
    object.insert("document_number", ui->documentNumberInput->text());
    object.insert("issuing_country", "Cameroon");
    object.insert("date_of_expiry", ui->expiryDateInput->date().toString("yyyy-MM-dd"));
    object.insert("optional_data", ui->optionalDataInput->text());
    return object;
}

QByteArray MrzForm::rawData(bool barkoderFormat) const
{
    QByteArrayList content;
    auto insert = [&content](const QString &field, const QString &value) {
        content.append((field + ": " + value).toUtf8());
    };

    insert("document_type", "National ID");
    insert("first_name", ui->firstNameInput->text());
    insert("last_name", ui->lastNameInput->text());
    insert("nationality", "Cameroonian");
    insert("gender", ui->genreMaleButton->isChecked() ? "MALE" : "FEMALE");
    insert("date_of_birth", ui->birthDateInput->date().toString("yyyy-MM-dd"));
    insert("document_number", ui->documentNumberInput->text());
    insert("issuing_country", "Cameroon");
    insert("date_of_expiry", ui->expiryDateInput->date().toString("yyyy-MM-dd"));
    insert("optional_data", ui->optionalDataInput->text());

    QJsonObject root;
    if (barkoderFormat) {
        QJsonArray data;

        QJsonObject object;
        object.insert("base64", "false");
        object.insert("value", QString::fromUtf8(content.join('\n')));
        object.insert("symbology", "MRZ");
        object.insert("date", "1773832622");
        data.append(object);

        root.insert("data", data);
        root.insert("security_data", object.value("date"));
        root.insert("security_hash", "");
    } else {
        root = data();
    }

    QJsonDocument doc(root);
    return doc.toJson();
}

void MrzForm::clear()
{
    ui->documentNumberInput->clear();
    ui->lastNameInput->clear();
    ui->firstNameInput->clear();
    ui->birthDateInput->clear();
    ui->genreMaleButton->toggle();
    ui->expiryDateInput->clear();
    ui->optionalDataInput->clear();
}
