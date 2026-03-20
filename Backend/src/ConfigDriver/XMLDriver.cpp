#include "XMLDriver.hpp"
#include "../Core.hpp"

#include <QFile>
#include <QXmlStreamReader>

namespace DTF {
namespace ConfigDriver {

using namespace DTF;

XMLDriver::XMLDriver(ConfigChild &config)
{
    Q_UNUSED(config)
}

ConfigChild &XMLDriver::getConfig()
{
    return m_config;
}

void XMLDriver::destroy()
{
    m_config.clear();
    delete this;
}

bool XMLDriver::load()
{
    QString path = CORE->console().configFileName();

    if(path.isEmpty()) {
        m_lastError = "No configiration file specified";
        return false;
    }

    QFile file(path);


    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_lastError = "Could not open file [" + path + "]";
        return false;
    }

    QXmlStreamReader xml(&file);
    ConfigChild *current = &m_config;

    while(!xml.atEnd()) {
        while(xml.readNext()) {
            if(xml.hasError()) {
                if(xml.atEnd())
                    break;

                m_lastError = xml.errorString();
                return false;
            }
            if(xml.text().trimmed().length()) {
                current->setValue(xml.text().trimmed().toString());
            }

            if(xml.isStartElement() &&
                    xml.name().toString() != "config" &&
                    xml.name().toString() != "") {

                if(current->findChildByKey(xml.name().toString())) {
                    current = current->findChildByKey(xml.name().toString());
                } else {
                    current = current->addChild(
                                ConfigChild(xml.text().toString(),
                                            xml.name().toString()));
                }
            }

            if(xml.isEndElement())
                break;
        }

        if(current)
            current = current->parent();

        if(current) {
            if(!current->findChildByKey(xml.name().toString())) {
                current->addChild(ConfigChild(xml.text().toString(),
                                              xml.name().toString()));
            }
        }
    }

    return true;
}

QString &XMLDriver::lastError()
{
    return m_lastError;
}


} // namespace ConfigDriver
} // namespace DTF

