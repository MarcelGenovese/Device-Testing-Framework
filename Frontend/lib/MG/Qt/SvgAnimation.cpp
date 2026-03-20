#include "SvgAnimation.hpp"
#include <QVariant>

namespace MG {
namespace Qt {

SvgAnimation::SvgAnimation(QString fileName, QWidget *parent)
    : QWidget(parent)
{
    setSvg(fileName);
}

void SvgAnimation::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    m_painter.begin(this);
    m_render.render(&m_painter);
    m_painter.end();
}

void SvgAnimation::start()
{
    connect(&m_render, &QSvgRenderer::repaintNeeded, this, &SvgAnimation::refresh);
}

void SvgAnimation::stop()
{
    disconnect(&m_render, &QSvgRenderer::repaintNeeded, this, &SvgAnimation::refresh);
}

void SvgAnimation::setSvg(QString fileName)
{
    m_render.load(fileName);
    setFixedSize(m_render.defaultSize());
}

void SvgAnimation::refresh()
{
    repaint();
}

} // namespace Qt
} // namespace MG

