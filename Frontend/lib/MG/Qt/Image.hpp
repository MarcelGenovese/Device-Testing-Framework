#ifndef MG_QT_IMAGE_HPP
#define MG_QT_IMAGE_HPP

#include <QLabel>
#include <QPixmap>

namespace MG {
namespace Qt {

class Image : public QLabel
{
public:
    explicit Image(QString fileName, QWidget *parent = 0);
    explicit Image(QWidget *parent = 0);

    void setImage(QString fileName);
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_IMAGE_HPP
