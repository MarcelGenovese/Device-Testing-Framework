#ifndef ACCOUNTCONTROLFORM_HPP
#define ACCOUNTCONTROLFORM_HPP

#include <QWidget>
#include "../Request/Request.hpp"
#include "MG/Qt/Overlay.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class AccountControlForm;
}

class AccountControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit AccountControlForm(QWidget *parent = 0);
    ~AccountControlForm();

public slots:
    void onRequestFinished(Request::Request request);

private slots:
    void on_lstAccounts_itemSelectionChanged();

    void on_btnCancel_clicked();

    void on_btnRemove_clicked();

    void on_btnSave_clicked();

    void on_toolButton_2_clicked();

    void on_txtUsername_textChanged(const QString &arg1);

private:
    Ui::AccountControlForm *m_ui;

    void processAccountsRequest(Request::Request &request);
    void processRolesRequest(Request::Request &request);
    void sendAccountsRequest();
    void sendRolesRequest();
    void sendAccountSaveRequest();
    void sendAccountDeleteRequest();
    void sendAccountAddRequest();

    bool m_lockEdit = false;
    bool m_firstLoad = true;

    MG::Qt::Overlay m_overlay;

};

} // namespace Form
} // namespace DTF

#endif // ACCOUNTCONTROLFORM_HPP
