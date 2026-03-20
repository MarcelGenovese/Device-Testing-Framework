#ifndef MG_QT_HTMLHIGHLIGHTER_HPP
#define MG_QT_HTMLHIGHLIGHTER_HPP

#include <QObject>

#include <QSyntaxHighlighter>
#include <QTextCharFormat>

namespace MG {
namespace Qt {


class HtmlHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    enum Construct {
        Entity,
        Tag,
        Comment,
        LastConstruct = Comment
    };

    HtmlHighlighter(QTextDocument *document);

    void setFormatFor(Construct construct,
                      const QTextCharFormat &format);
    QTextCharFormat formatFor(Construct construct) const
        { return m_formats[construct]; }

protected:
    enum State {
        NormalState = -1,
        InComment,
        InTag
    };

    void highlightBlock(const QString &text);

private:
    QTextCharFormat m_formats[LastConstruct + 1];
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_HTMLHIGHLIGHTER_HPP
