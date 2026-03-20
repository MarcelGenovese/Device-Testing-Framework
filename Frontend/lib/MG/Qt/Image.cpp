#include "Image.hpp"

namespace MG {
namespace Qt {

Image::Image(QWidget *parent)
    : QLabel(parent)
{

}

void Image::setImage(QString fileName)
{
    QPixmap pixmap(fileName);
    setPixmap(pixmap);
    setFixedSize(pixmap.size());
}

Image::Image(QString fileName, QWidget *parent)
    : QLabel(parent)
{
    setImage(fileName);
}

} // namespace Qt
} // namespace MG

