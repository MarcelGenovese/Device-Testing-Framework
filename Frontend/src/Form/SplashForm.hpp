#ifndef DTF_FORM_SPLASHFORM_HPP
#define DTF_FORM_SPLASHFORM_HPP

#include <QSplashScreen>
#include <QPixmap>

namespace DTF {
namespace Form {

class SplashForm : public QSplashScreen
{
public:
    SplashForm(QPixmap pixmap);
};

} // namespace Form
} // namespace DTF

#endif // DTF_FORM_SPLASHFORM_HPP
