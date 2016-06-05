#ifndef DTF_FORM_REPORTCONTROLFORM_HPP
#define DTF_FORM_REPORTCONTROLFORM_HPP

#include <QWidget>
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

private:
    Ui::ReportControlForm *m_ui;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_REPORTCONTROLFORM_HPP
