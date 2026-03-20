#ifndef ABOUTFORM_HPP
#define ABOUTFORM_HPP

#include <QWidget>

namespace Ui {
class AboutForm;
}

class AboutForm : public QWidget
{
    Q_OBJECT

public:
    explicit AboutForm(QWidget *parent = 0);
    ~AboutForm();

private slots:
    void on_label_3_linkActivated(const QString &link);

    void on_label_4_linkActivated(const QString &link);

private:
    Ui::AboutForm *ui;
};

#endif // ABOUTFORM_HPP
