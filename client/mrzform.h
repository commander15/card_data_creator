#ifndef MRZFORM_H
#define MRZFORM_H

#include <QWidget>
#include <QJsonObject>

namespace Ui {
class MrzForm;
}

class MrzForm : public QWidget
{
    Q_OBJECT

public:
    explicit MrzForm(QWidget *parent = nullptr);
    ~MrzForm();

    QJsonObject data() const;
    QByteArray rawData(bool barkoderFormat = true) const;

public slots:
    void clear();

private:
    Ui::MrzForm *ui;
};

#endif // MRZFORM_H
