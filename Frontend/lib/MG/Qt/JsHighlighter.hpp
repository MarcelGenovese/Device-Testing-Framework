#ifndef MG_QT_JSHIGHLIGHTER_HPP
#define MG_QT_JSHIGHLIGHTER_HPP

#include <QObject>

#include <QSyntaxHighlighter>
#include <QTextCharFormat>

QT_BEGIN_NAMESPACE
class QTextDocument;
QT_END_NAMESPACE

namespace MG {
namespace Qt {

class JsHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    JsHighlighter(QTextDocument *parent = 0);

protected:
    void highlightBlock(const QString &text) Q_DECL_OVERRIDE;

private:
    struct HighlightingRule
    {
        QRegExp pattern;
        QTextCharFormat format;
    };
    QVector<HighlightingRule> highlightingRules;

    QRegExp commentStartExpression;
    QRegExp commentEndExpression;

    QTextCharFormat keywordFormat;
    QTextCharFormat classFormat;
    QTextCharFormat singleLineCommentFormat;
    QTextCharFormat multiLineCommentFormat;
    QTextCharFormat quotationFormat;
    QTextCharFormat functionFormat;
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_JSHIGHLIGHTER_HPP
