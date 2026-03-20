#include "ConfigChild.hpp"

namespace DTF {



ConfigChild::ConfigChild(ConfigChild *parent)
    :m_parent(parent)
{

}

ConfigChild::ConfigChild(QVariant value, QString key, ConfigChild *parent)
    :m_key(key), m_value(value), m_parent(parent)
{

}

ConfigChild::ConfigChild(QString key, ConfigChild *parent)
    :m_key(key), m_parent(parent)
{

}

void ConfigChild::merge(ConfigChild &target, ConfigChild &source)
{
    target.addChilds(source.getChilds());
}

ConfigChild &ConfigChild::operator[](const QString key)
{
    return *findChildByKey(key);
}

void ConfigChild::operator=(QVariant value)
{
    setValue(value);
}

QString &ConfigChild::key()
{
    return m_key;
}

QVariant &ConfigChild::value()
{
    return m_value;
}

QList<ConfigChild> &ConfigChild::getChilds()
{
    return m_childs;
}

ConfigChild &ConfigChild::getChild(int id)
{
    return m_childs[id];
}

void ConfigChild::setKey(QString key)
{
    m_key = key;
}

void ConfigChild::setValue(QVariant value)
{
    m_value = value;
}

ConfigChild *ConfigChild::findChildByKey(QString key)
{
    for(int i = 0; i < m_childs.length(); ++i) {
        if(m_childs[i].key() == key) {
            return &m_childs[i];
        }
    }

    addChild(ConfigChild(key));

    return &m_childs.last();
}

ConfigChild* ConfigChild::addChild(ConfigChild config)
{
    config.setParent(this);
    m_childs.append(config);

    return &m_childs.last();
}

void ConfigChild::addChilds(QList<ConfigChild> childs)
{
    ConfigChild child;
    foreach(child, childs) {
        if(!findChildByKey(child.key())) {
            m_childs.append(child);
        } else {
            findChildByKey(child.key())->setValue(child.value());
            findChildByKey(child.key())->addChilds(child.getChilds());
        }
    }
}

void ConfigChild::clear()
{
    m_childs.clear();
}

ConfigChild *ConfigChild::parent() const
{
    return m_parent;
}

void ConfigChild::setParent(ConfigChild *parent)
{
    m_parent = parent;
}

} // namespace DTF

