#ifndef PROGRAMCONTROLFORM_HPP
#define PROGRAMCONTROLFORM_HPP

#include <QWidget>
#include "../Request/Request.hpp"
#include "MG/Qt/Overlay.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class ProgramControlForm;
}

class ProgramControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ProgramControlForm(QWidget *parent = 0);
    ~ProgramControlForm();

private slots:
     void on_lstPrograms_itemSelectionChanged();
    void on_pushButton_clicked();
    void onRequestFinished(Request::Request request);

private:
    Ui::ProgramControlForm *m_ui;

    void processProgramsRequest(Request::Request &request);
    void sendProgramsRequest();
    void sendProgramsSaveRequest();
    void sendProgramsDeleteRequest();
    void sendProgramsAddRequest();

    bool m_lockEdit = false;
    bool m_firstLoad = true;

    MG::Qt::Overlay m_overlay;
};

} // namespace Form
} // namespace DTF

#endif // PROGRAMCONTROLFORM_HPP
