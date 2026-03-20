#include "SplashForm.hpp"

namespace DTF {
namespace Form {

SplashForm::SplashForm(QPixmap pixmap)
    :QSplashScreen(pixmap)
{
    setWindowFlags(Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::FramelessWindowHint);
    //setMask(this->pixmap().mask());
}

} // namespace Form
} // namespace DTF

