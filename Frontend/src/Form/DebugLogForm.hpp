#ifndef DTF_FORM_DEBUGLOGFORM_HPP
#define DTF_FORM_DEBUGLOGFORM_HPP

#include <QWidget>
#include "Request/Request.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class DebugLogForm;
}

class DebugLogForm : public QWidget
{
    Q_OBJECT

public:
    explicit DebugLogForm(QWidget *parent = 0);
    ~DebugLogForm();
    void requestCompleted(Request::Request request);

private:
    Ui::DebugLogForm *ui;

};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_DEBUGLOGFORM_HPP
