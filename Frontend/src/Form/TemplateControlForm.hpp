#ifndef DTF_FORM_TEMPLATECONTROLFORM_HPP
#define DTF_FORM_TEMPLATECONTROLFORM_HPP

#include <QWidget>
#include "Request/Request.hpp"
#include <MG/Qt/Overlay.hpp>
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class TemplateControlForm;
}

class TemplateControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit TemplateControlForm(QWidget *parent = 0);
    ~TemplateControlForm();

private slots:
     void on_lstTemplates_itemSelectionChanged();
    void on_pushButton_clicked();
    void onRequestFinished(Request::Request request);

    void on_txtTitle_textChanged(const QString &arg1);

    void on_toolButton_clicked();

    void on_btnSave_clicked();

    void on_btnRemove_clicked();

    void on_btnEdit_clicked();

    void on_lstTemplates_doubleClicked(const QModelIndex &index);

private:
    Ui::TemplateControlForm *m_ui;

    void processTemplatesRequest(Request::Request &request);
    void sendTemplatesRequest();
    void sendTemplateSavRequest();
    void sendTemplateDelRequest();
    void sendTemplateAddRequest();

    bool m_lockEdit = false;
    bool m_firstLoad = true;

    MG::Qt::Overlay m_overlay;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_TEMPLATECONTROLFORM_HPP
