#include <QCoreApplication>
#include <QTextStream>
#include <QCommandLineParser>
#include <QCommandLineOption>

#include "engine.h"

#include <xlsxdocument.h>

QTextStream out(stdout);
QTextStream in(stdin);

void setupEngine(Engine &engine, QCoreApplication &app);

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName("CardDataCreator");
    app.setApplicationVersion("1.0");

    Engine engine;
    setupEngine(engine, app);
    if (!engine.start()) {
        return 1;
    }

    return app.exec();
}

void setupEngine(Engine &engine, QCoreApplication &app)
{
    QCommandLineParser parser;
    parser.setApplicationDescription(app.applicationName());
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument("output", "Path to the XLSX file to write (required)", "<output.xlsx>");

    // Http options
    QCommandLineOption httpPortOption({ "p", "port" }, "HTTP server port, default to 8000", "port", "8000");
    parser.addOptions({ httpPortOption });

    // Output file options
    QCommandLineOption outputSheetOption({ "s", "sheet" }, "Sheet where data must be written, default to first sheet", "sheet");
    QCommandLineOption overwriteOption({ "w", "overwrite" }, "Override existing output file content, append only if not specified");
    parser.addOptions({ outputSheetOption, overwriteOption });

    // Sheet options

    QCommandLineOption startRowOption(
        { "S", "start-row" },
        "Row number where the data must be written from, default is 2",
        "start-row", "2");

    QCommandLineOption numberColumnOption(
        { "R", "number-column" },
        "Column number for numbering",
        "column", "0");

    QCommandLineOption guideColumnOption(
        { "D", "guide-column" },
        "Column number used to check if a row has been filled with data, default is 2",
        "column", "2");

    QCommandLineOption documentTypeColumnOption(
        {"T", "document-type"},
        "Column number where the Document Type should be written",
        "column");

    QCommandLineOption documentNumberColumnOption(
        {"U", "document-number"},
        "Column number where the Document Number should be written",
        "column");

    QCommandLineOption firstNameColumnOption(
        {"F", "first-name"},
        "Column number where the First Name / Given Names should be written",
        "column");

    QCommandLineOption lastNameColumnOption(
        {"L", "last-name"},
        "Column number where the Last Name / Family Name should be written",
        "column");

    QCommandLineOption genderColumnOption(
        {"G", "gender"},
        "Column number where the Gender (M/F/X/…) should be written",
        "column");

    QCommandLineOption dateOfBirthColumnOption(
        {"B", "date-of-birth"},
        "Column number where the Date of Birth should be written",
        "column");

    QCommandLineOption dateOfExpiryColumnOption(
        {"E", "expiry-date"},
        "Column number where the Date of Expiry should be written",
        "column");

    QCommandLineOption nationalityColumnOption(
        {"N", "nationality"},
        "Column number where the Nationality should be written",
        "column");

    QCommandLineOption issuingCountryColumnOption(
        {"I", "issuing-country"},
        "Column number where the Issuing Country / Authority should be written",
        "column");

    QCommandLineOption optionalDataColumnOption(
        {"O", "optional-data"},
        "Column number where the Optional Data field should be written",
        "column");

    parser.addOptions(
        {
            startRowOption, numberColumnOption, guideColumnOption,
            documentTypeColumnOption, documentNumberColumnOption,
            firstNameColumnOption, lastNameColumnOption,
            genderColumnOption,
            dateOfBirthColumnOption, dateOfExpiryColumnOption,
            nationalityColumnOption, issuingCountryColumnOption,
            optionalDataColumnOption
        });

    parser.process(app);

    // Server setup
    engine.setServerPort(parser.value(httpPortOption).toInt());

    // Document creation/opening
    QXlsx::Document *doc = nullptr;
    const QStringList positionalArgs = parser.positionalArguments();
    if (positionalArgs.isEmpty()) {
        const QString fileName = "output.xlsx";
        doc = new QXlsx::Document(fileName, &app);
        doc->setProperty("fileName", fileName);
    } else {
        doc = new QXlsx::Document(positionalArgs.first(), &app);
        doc->setProperty("fileName", positionalArgs.first());
    }

    // Sheet selection
    if (parser.isSet(outputSheetOption)) {
        doc->selectSheet(parser.value(outputSheetOption));
    }

    // Document configuration generation
    DocumentConfiguration config;
    config.startRow = parser.value(startRowOption).toInt();
    config.numberColumn = parser.value(numberColumnOption).toInt();
    config.guideColumn = parser.value(guideColumnOption).toInt();

    if (parser.isSet(documentTypeColumnOption)) {
        config.documentTypeColumn = parser.value(documentTypeColumnOption).toInt();
    }

    if (parser.isSet(documentNumberColumnOption)) {
        config.documentNumberColumn = parser.value(documentNumberColumnOption).toInt();
    }

    if (parser.isSet(firstNameColumnOption)) {
        config.firstNameColumn = parser.value(firstNameColumnOption).toInt();
    }

    if (parser.isSet(lastNameColumnOption)) {
        config.lastNameColumn = parser.value(lastNameColumnOption).toInt();
    }

    if (parser.isSet(genderColumnOption)) {
        config.genderColumn = parser.value(genderColumnOption).toInt();
    }

    if (parser.isSet(dateOfBirthColumnOption)) {
        config.dateOfBirthColumn = parser.value(dateOfBirthColumnOption).toInt();
    }

    if (parser.isSet(dateOfExpiryColumnOption)) {
        config.dateOfExpiryColumn = parser.value(dateOfExpiryColumnOption).toInt();
    }

    if (parser.isSet(nationalityColumnOption)) {
        config.nationalityColumn = parser.value(nationalityColumnOption).toInt();
    }

    if (parser.isSet(issuingCountryColumnOption)) {
        config.issuingCountryColumn = parser.value(issuingCountryColumnOption).toInt();
    }

    if (parser.isSet(optionalDataColumnOption)) {
        config.optionalDataColumn = parser.value(optionalDataColumnOption).toInt();
    }

    engine.setDocument(doc, config);
}
