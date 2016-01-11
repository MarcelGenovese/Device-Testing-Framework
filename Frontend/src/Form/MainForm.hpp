#ifndef DTF_FORM_MAINFORM_HPP
#define DTF_FORM_MAINFORM_HPP

#include <QMainWindow>
#include "MG/Qt/Overlay.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class MainForm;
}

class MainForm : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainForm(QWidget *parent = 0);
    ~MainForm();

public slots:
    void resizeEvent(QResizeEvent *event);

private slots:
    void sessionInvalid();
    void sessionValid();

    void on_actionExit_triggered();

    void on_actionDisconnect_triggered();

    void on_actionLogout_triggered();

private:
    Ui::MainForm *m_ui;
    MG::Qt::Overlay m_overlay;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_MAINFORM_HPP
