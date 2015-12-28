#ifndef CORE_HPP
#define CORE_HPP

#include <QObject>

namespace DTF
{

class Core : public QObject
{
  Q_OBJECT
public:
  explicit Core(QObject *parent = 0);

signals:

public slots:
  void bootstrap();
};

} // Namespace DTF

#endif // CORE_HPP
