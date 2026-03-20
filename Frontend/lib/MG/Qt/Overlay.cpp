#include "Overlay.hpp"
#include <QSizePolicy>
#ifdef QT_DEBUG
#include <QDebug>
#endif

#include <QLabel>
#include <QSpacerItem>

namespace MG {
namespace Qt {

Overlay::Overlay(QWidget *parent)
    : QLabel(parent),
      m_effect(this),
      m_fade(&m_effect, "opacity")
{
    setOpacity(0.75);
    setGraphicsEffect(&m_effect);
    setStyleSheet("background-color: black;");

    m_fade.setEasingCurve(QEasingCurve::InOutQuad);
    m_fade.setDuration(400);

    setVisible(false);
    generateUi();

    connect(&m_fade, &QPropertyAnimation::finished,
            this, &Overlay::onAnimationFinished);
}

void Overlay::show(QString textRow1, QString textRow2, bool anim)
{
    m_text1->setText(textRow1);
    m_text2->setText(textRow2);

    if(anim) {
        m_svg->show();
        m_svg->start();
    }

    m_active = true;
    raise();
    m_fade.setStartValue(0.01);
    m_fade.setEndValue(m_opacity);
    m_fade.start();
    setVisible(true);
}

void Overlay::hide()
{
    m_fade.setStartValue(m_opacity);
    m_fade.setEndValue(0.01);
    m_fade.start();

    m_hide = true;
    removeEventFilter(this);
}

void Overlay::setText1(QString text)
{
    m_text1->setText(text);
}

void Overlay::setText2(QString text)
{
    m_text2->setText(text);
}

void Overlay::message(QString textRow1, QString textRow2, QString icon,
                      bool lockScreen)
{
    if(m_active) {
        if(!textRow1.isEmpty())
            m_text1->setText(textRow1);
        if(!textRow2.isEmpty())
            m_text2->setText(textRow2);
    } else {
        show(textRow1, textRow2, false);
    }

    if(!lockScreen)
        installEventFilter(this);
    m_image->setImage(icon);
    m_image->show();
    m_svg->hide();
}

void Overlay::setOpacity(qreal opacity)
{
    m_effect.setOpacity(opacity);
    m_opacity = opacity;
}

bool Overlay::eventFilter(QObject *target, QEvent *event)
{
    if(event->type() == QEvent::MouseButtonRelease ||
            event->type() == QEvent::KeyRelease) {
        hide();
    }

    return QWidget::eventFilter(target, event);
}

void Overlay::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);

    QSize size;
    if(m_margin) {

    } else {
        size.setHeight(parentWidget()->height()-m_margin*2);
        size.setWidth(parentWidget()->width()-m_margin*2);
        resize(size);
        this->move(m_margin, m_margin);
    }
}

void Overlay::onAnimationFinished()
{
    if(m_hide) {
        m_active = false;
        this->setVisible(false);
        m_hide = false;
        m_svg->stop();
        m_svg->hide();
        m_image->hide();
    } else {
        this->setFocus();
    }
}

void Overlay::setSvgSize(int width, int height)
{
    m_svg->setFixedSize(width, height);
}

void Overlay::setMargin(quint32 margin)
{
    m_margin = margin;
}

void Overlay::generateUi()
{
    QHBoxLayout *layoutMain = new QHBoxLayout(this);
    QVBoxLayout *layoutCenter = new QVBoxLayout();
    QHBoxLayout *layoutIcon = new QHBoxLayout();

    m_image = new Image(":/img/warning.png");
    m_svg  = new SvgAnimation(":/img/loading.svg");
    m_image->hide();
    m_svg->hide();
    m_svg->setFixedSize(120, 120);
    m_text1 = new QLabel();
    m_text2 = new QLabel();
    m_text1->setStyleSheet("font-size: 19px; color: white;");
    m_text2->setStyleSheet("font-size: 14px; color: white;");

    layoutMain->addWidget(m_text1);
    layoutMain->addWidget(m_text2);

    m_text1->setText("Text row 1 dfdsfsdfsffdds");
    m_text2->setText("Text row 2");
    m_text1->setAlignment(::Qt::AlignCenter);
    m_text2->setAlignment(::Qt::AlignCenter);

    layoutMain->addStretch();
    layoutMain->addLayout(layoutCenter);
    layoutMain->addStretch();

    layoutIcon->setMargin(0);
    layoutIcon->setContentsMargins(0, 0, 0, 0);
    layoutIcon->addStretch();
    layoutIcon->addWidget(m_svg);
    layoutIcon->addWidget(m_image);
    layoutIcon->addStretch();

    layoutCenter->addStretch();
    layoutCenter->addLayout(layoutIcon);
    layoutCenter->addWidget(m_text1);
    layoutCenter->addWidget(m_text2);
    layoutCenter->addStretch();
}

} // namespace Qt
} // namespace MG

