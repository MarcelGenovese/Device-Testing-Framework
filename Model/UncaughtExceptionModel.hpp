#ifndef DTF_MODEL_UNCAUGHTEXCEPTIONMODEL_HPP
#define DTF_MODEL_UNCAUGHTEXCEPTIONMODEL_HPP

#include "Model.hpp"
#include "ProgramModel.hpp"
#include <QString>

namespace DTF {
namespace Model {

class UncaughtExceptionModel : public Model
{
public:
    UncaughtExceptionModel();

    QString text();
    QStringList backtrace();
    quint32 line();
    ProgramModel program();

    void setText(QString text);
    void setBacktrace(QStringList backtrace);
    void setLine(quint32 line);
    void setProgram(ProgramModel &model);

private:
    enum {
        TEXT,
        LINE,
        BACKTRACE,
        PROGRAM
    };
};

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_UNCAUGHTEXCEPTIONMODEL_HPP
