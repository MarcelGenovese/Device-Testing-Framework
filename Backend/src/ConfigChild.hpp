#ifndef DTF_CONFIGCHILD_HPP
#define DTF_CONFIGCHILD_HPP

#include <QVariant>
#include <QList>
#include <QString>

namespace DTF {

class ConfigChild
{
public:

    ConfigChild(ConfigChild *parent = 0);
    ConfigChild(QVariant value, QString key, ConfigChild *parent = 0);
    ConfigChild(QString key, ConfigChild *parent = 0);

    static void merge(ConfigChild &first, ConfigChild &second);

    ConfigChild &operator[](const QString key);
    void operator=(QVariant value);

    QString &key();
    QVariant &value();
    QList<ConfigChild> &getChilds();
    ConfigChild &getChild(int id);
    void setKey(QString key);
    void setValue(QVariant value);
    ConfigChild *findChildByKey(QString key);

    //hasChild();

    ConfigChild* addChild(ConfigChild config);
    void addChilds(QList<ConfigChild> childs);
    void clear();

    ConfigChild *parent() const;
    void setParent(ConfigChild *parent);

private:
    QString m_key;
    QVariant m_value;

    QList<ConfigChild> m_childs;
    ConfigChild *m_parent = 0;
};

} // namespace DTF

#endif // DTF_CONFIGCHILD_HPP
