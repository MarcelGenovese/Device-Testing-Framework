#ifndef DTF_FORM_HTMLDESIGNERFORM_HPP
#define DTF_FORM_HTMLDESIGNERFORM_HPP

#include <QWidget>

namespace DTF {
namespace Form {

namespace Ui {
class HtmlDesignerForm;
}

class HtmlDesignerForm : public QWidget
{
    Q_OBJECT

public:
    explicit HtmlDesignerForm(QWidget *parent = 0);
    ~HtmlDesignerForm();

private:
    Ui::HtmlDesignerForm *ui;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_HTMLDESIGNERFORM_HPP
