#ifndef DTF_FORM_LOGINFORM_HPP
#define DTF_FORM_LOGINFORM_HPP

#include <QDialog>
#include <QStatusBar>
#include <QToolButton>

#include "MG/Qt/Overlay.hpp"
#include "Request/Request.hpp"
#include "MainForm.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class LoginForm;
}

class LoginForm : public QDialog
{
    Q_OBJECT

public:
    explicit LoginForm(QWidget *parent = 0);
    void resizeEvent(QResizeEvent *);
    ~LoginForm();

public slots:
    void disconnect();

private slots:

    void init();
    void on_btnSave_clicked();
    void loadHosts();
    void saveHosts();
    void checkForm();
    void on_btnAddHost_clicked();
    void on_btnRemoveHost_clicked();
    void on_lstHosts_currentTextChanged(const QString &arg1);
    void languageChanged(QString lang);
    void changeLanguage();
    void changeStyle();
    void socketError(QString error);
    void requestCompleted(Request::Request request);

    void on_lstAccounts_currentTextChanged(const QString &arg1);

    void on_txtPassword_textChanged(const QString &arg1);

    void on_txtConnectionName_textChanged(const QString &arg1);

    void on_txtConnectionHost_textChanged(const QString &arg1);

    void on_txtConnectionPort_textChanged(const QString &arg1);

    void on_btnLogin_clicked();

    void on_btnLoadAccounts_clicked();

    void connecting();
    void connected();
    void disconnected();
    void connect();

    void on_lstAccounts_currentIndexChanged(int index);

private:
    Ui::LoginForm *m_ui;
    MG::Qt::Overlay m_overlay;

    QStatusBar*     m_bar;
    QLabel          m_statusConnection;
    QLabel          m_statusIcon;
    QToolButton     m_statusLangIcon;
    QToolButton     m_statusStyleIcon;
    QToolButton     m_statusInfoIcon;

    bool            m_init = true;

    MainForm        m_mainForm;

    void on_frmLogin_finished(int result);

    void about();
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_LOGINFORM_HPP
