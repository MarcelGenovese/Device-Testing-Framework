#ifndef SCRIPT_HPP
#define SCRIPT_HPP

#include <QObject>

class Script : public QObject
{
    Q_OBJECT
public:
    explicit Script(QObject *parent = 0);

signals:

public slots:
};

#endif // SCRIPT_HPP
