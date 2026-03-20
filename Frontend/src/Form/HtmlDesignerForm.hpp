#include "ui_HtmlDesignerForm.h"

#include <QWidget>
#include "Model/TemplateModel.hpp"
#include <QMap>
#include "MG/Qt/HtmlHighlighter.hpp"
#include "Request/Request.hpp"
#include <QtScript/QScriptEngine>
#include "MG/Qt/CodeEditor.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class HtmlDesignerForm;
}

class HtmlDesignerForm : public QWidget
{
    Q_OBJECT

public:
    explicit HtmlDesignerForm(Model::TemplateModel tpl, QWidget *parent = 0);
    ~HtmlDesignerForm();

    void onRequestFinished(Request::Request request);

    static void closeAll();

private slots:
    void on_btnCancel_clicked();

    void txtCode_textChanged();

    void on_btnUndo_clicked();

    void on_btnRedo_clicked();

    void txtCode_redoAvailable(bool b);

    void txtCode_undoAvailable(bool b);

    void on_btnPaste_clicked();

    void on_btnCopy_clicked();

    void txtCode_copyAvailable(bool b);

    void on_btnSave_clicked();

private:
    Ui::HtmlDesignerForm *ui;
    Model::TemplateModel m_tpl;

    static QMap<quint32, HtmlDesignerForm*> m_instances;

    MG::Qt::HtmlHighlighter* highlighter;
    MG::Qt::CodeEditor txtCode;
};


} // namespace Form
} // namespace DTF
