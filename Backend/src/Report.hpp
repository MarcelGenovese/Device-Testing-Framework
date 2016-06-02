#ifndef DTF_REPORT_HPP
#define DTF_REPORT_HPP

#include <QObject>

namespace DTF {

class Report : public QObject
{
    Q_OBJECT
public:
    explicit Report(QObject *parent = 0);

signals:

public slots:
};

} // namespace DTF

#endif // DTF_REPORT_HPP