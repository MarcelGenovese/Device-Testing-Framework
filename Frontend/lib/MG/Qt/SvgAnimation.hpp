#ifndef MG_QT_SVGANIMATION_HPP
#define MG_QT_SVGANIMATION_HPP

#include <QWidget>
#include <QSvgRenderer>
#include <QPainter>

namespace MG {
namespace Qt {

class SvgAnimation : public QWidget
{
    Q_OBJECT
public:
    explicit SvgAnimation(QString fileName, QWidget *parent = 0);

    virtual void paintEvent(QPaintEvent *event);

    void start();
    void stop();
    void setSvg(QString fileName);

signals:

public slots:

private:
    void refresh();
    QSvgRenderer m_render;
    QPainter m_painter;
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_SVGANIMATION_HPP
