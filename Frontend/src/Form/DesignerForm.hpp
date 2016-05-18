#ifndef DTF_FORM_DESIGNERFORM_HPP
#define DTF_FORM_DESIGNERFORM_HPP

#include <QWidget>
#include "Model/ProgramModel.hpp"
#include <QMap>
#include "MG/Qt/JsHighlighter.hpp"
#include "Request/Request.hpp"
#include <QtScript/QScriptEngine>
#include "MG/Qt/CodeEditor.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class DesignerForm;
}

class DesignerForm : public QWidget
{
    Q_OBJECT

public:
    explicit DesignerForm(Model::ProgramModel program, QWidget *parent = 0);
    ~DesignerForm();

    void onRequestFinished(Request::Request request);

    static void closeAll();

private slots:
    void on_btnCancel_clicked();

    void on_txtCode_textChanged();

    void on_btnUndo_clicked();

    void on_btnRedo_clicked();

    void on_txtCode_redoAvailable(bool b);

    void on_txtCode_undoAvailable(bool b);

    void on_btnPaste_clicked();

    void on_btnCopy_clicked();

    void on_txtCode_copyAvailable(bool b);

    void on_btnSave_clicked();

private:
    Ui::DesignerForm *ui;
    Model::ProgramModel m_program;

    static QMap<quint32, DesignerForm*> m_instances;

    MG::Qt::JsHighlighter* highlighter;
    MG::Qt::CodeEditor txtCode;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_DESIGNERFORM_HPP
