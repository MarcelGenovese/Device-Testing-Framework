#ifndef DTF_FORM_REPORTCONTROLFORM_HPP
#define DTF_FORM_REPORTCONTROLFORM_HPP

#include <QWidget>
#include <QTableWidgetItem>
#include "Request/Request.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class ReportControlForm;
}

class ReportControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ReportControlForm(QWidget *parent = 0);
    ~ReportControlForm();

public slots:
    void onRequestFinished(Request::Request request);

private slots:
    void on_pushButton_clicked();

    void sendReportRequest();
    void sendAccountsRequest();

    void on_chkTextFilter_clicked();

    void on_chkPiority_clicked();

    void on_chkDateTime_clicked();

    void on_chkAccount_clicked();

    void on_chkLimit_clicked();

    void on_txtTextFilter_textChanged(const QString &arg1);

    void on_btnPass_clicked();

    void on_txtDateTime_timeChanged(const QTime &time);

    void on_lstAccounts_currentTextChanged(const QString &arg1);

    void on_txtLimit_valueChanged(int arg1);

    void on_btnFail_clicked();

    void on_btnClear_clicked();

    void on_toolButton_2_clicked();

    void on_toolButton_clicked();

    void on_lstReport_doubleClicked(const QModelIndex &index);

    void on_lstReport_currentItemChanged(QTableWidgetItem *current, QTableWidgetItem *previous);

private:
    Ui::ReportControlForm *m_ui;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_REPORTCONTROLFORM_HPP
