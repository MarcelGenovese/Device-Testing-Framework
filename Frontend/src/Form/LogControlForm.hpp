#ifndef DTF_FORM_LOGCONTROLFORM_HPP
#define DTF_FORM_LOGCONTROLFORM_HPP

#include <QWidget>
#include "Request/Request.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class LogControlForm;
}

class LogControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit LogControlForm(QWidget *parent = 0);
    ~LogControlForm();

public slots:
    void onRequestFinished(Request::Request request);

private slots:
    void on_pushButton_clicked();

    void on_btnClear_clicked();

    void sendLogRequest();
    void sendAccountsRequest();

private:
    Ui::LogControlForm *m_ui;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_LOGCONTROLFORM_HPP
