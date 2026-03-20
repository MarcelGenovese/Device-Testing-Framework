#ifndef MODULECONTROLFORM_HPP
#define MODULEMCONTROLFORM_HPP

#include <QWidget>
#include "../Request/Request.hpp"
#include "MG/Qt/Overlay.hpp"
#include "DesignerForm.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class ModuleControlForm;
}

class ModuleControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ModuleControlForm(QWidget *parent = 0);
    ~ModuleControlForm();

private slots:
     void on_lstPrograms_itemSelectionChanged();
    void on_pushButton_clicked();
    void onRequestFinished(Request::Request request);

    void on_btnSave_clicked();

    void on_txtTitle_textChanged(const QString &arg1);

    void on_toolButton_clicked();

    void on_btnRemove_clicked();

    void on_btnEdit_clicked();

    void on_lstPrograms_doubleClicked(const QModelIndex &index);

private:
    Ui::ModuleControlForm *m_ui;

    void processModulesRequest(Request::Request &request);
    void sendModulesRequest();
    void sendProgramSaveRequest();
    void sendProgramDeleteRequest();
    void sendProgramAddRequest();

    bool m_lockEdit = false;
    bool m_firstLoad = true;

    MG::Qt::Overlay m_overlay;
};

} // namespace Form
} // namespace DTF

#endif // MODULECONTROLFORM_HPP
