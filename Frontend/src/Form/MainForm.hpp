#ifndef DTF_FORM_MAINFORM_HPP
#define DTF_FORM_MAINFORM_HPP

#include <QMainWindow>
#include "MG/Qt/Overlay.hpp"
#include "Request/Request.hpp"

#include <QLabel>
#include <QToolButton>
#include <QQmlEngine>
#include <QtQuickWidgets/QQuickWidget>
#include "Model/InterfaceModel.hpp"
#include "Model/InterfaceSignalModel.hpp"
#include <QQuickItem>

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
    MG::Qt::Overlay *overlay();

    void setInterface(Model::InterfaceModel iface);

public slots:
    void resizeEvent(QResizeEvent *event);
    void requestCompleted(Request::Request request);
    void requestLogout(Request::Request request);
    void requestProgramStart(Request::Request request);
    void requestPrograms(Request::Request request);
    void requestProgramStop(Request::Request request);
    void requestProgramPause(Request::Request request);
    void requestProgramLoad(Request::Request request);
    void requestProgramUnload(Request::Request request);

    void programUnloaded();
    void programLoaded();
    void programStarted();
    void programStopped();
    void programPaused();

    void interfaceSignal(Model::InterfaceSignalModel model);

private slots:
    void sessionInvalid();
    void sessionValid();
    void sessionChanged();

    void on_actionExit_triggered();

    void on_actionDisconnect_triggered();

    void on_actionLogout_triggered();

    void on_actionAccounts_triggered();

    void showContent();

    void on_actionPrograms_triggered();

    void on_actionModules_triggered();

    void on_actionLog_triggered();

    void connected();
    void disconnected();

    void on_statusSessionType_clicked();

    void on_actionStart_triggered();

    void on_actionPause_triggered();

    void on_actionStop_triggered();

    void on_actionLoad_Program_triggered();

    void on_actionUnload_triggered();

    void on_actionReport_triggered();

    void on_actionActionInterface_triggered();

    void on_actionTemplates_triggered();

    void on_actionAbout_triggered();

    void on_actionDebug_Log_triggered();

private:
    Ui::MainForm *m_ui;
    MG::Qt::Overlay m_overlay;
    void clearLayoutContent();

    QLabel m_statusConnection;
    QLabel m_statusIcon;
    QLabel m_statusSessionTypeIcon;
    QLabel m_statusAccountIcon;
    QLabel m_statusAccountName;
    QToolButton m_statusSessionType;
    QLabel m_statusProgramIcon;
    QLabel m_statusProgramName;

    bool m_sessionInvalid = true;
    bool m_programsRequested = false;

    void checkProgramControls();

    void resetProgramControls();
    QQmlEngine *m_engine;
    QQuickWidget *m_widget = 0;
    MG::Qt::Overlay *m_quickOverlay = 0;

};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_MAINFORM_HPP
