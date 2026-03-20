#ifndef MG_QT_OVERLAY_HPP
#define MG_QT_OVERLAY_HPP

#include <QLabel>
#include <QEvent>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "SvgAnimation.hpp"
#include "Image.hpp"

namespace MG {
namespace Qt {

class Overlay : public QLabel
{
    Q_OBJECT
public:
    explicit Overlay(QWidget *parent = 0);

    void show(QString textRow1 = "", QString textRow2 = "", bool anim = true);
    void hide();
    void setText1(QString text);
    void setText2(QString text);
    void message(QString textRow1 = "", QString textRow2 = "",
                 QString icon = "", bool lockScreen = false);

    void setOpacity(qreal opacity);

    bool eventFilter(QObject *target, QEvent *event);
    void resizeEvent(QResizeEvent *event);
    void centerWidget();

    void onAnimationFinished();
    void setSvgSize(int width, int height);
    void setMargin(quint32 margin);

signals:

public slots:

private:
    QGraphicsOpacityEffect m_effect;
    QPropertyAnimation m_fade;
    void generateUi();
    qreal m_opacity;
    bool m_hide = false;
    bool m_active = false;

    QLabel *m_text1;
    QLabel *m_text2;
    SvgAnimation *m_svg;
    Image *m_image;
    quint32 m_margin = 0;
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_OVERLAY_HPP
