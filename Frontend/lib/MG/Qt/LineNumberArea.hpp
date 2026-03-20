#ifndef MG_QT_LINENUMBERAREA_HPP
#define MG_QT_LINENUMBERAREA_HPP

#include <QWidget>

namespace MG {
namespace Qt {

class LineNumberArea : public QWidget
{
public:
    LineNumberArea(CodeEditor *editor) : QWidget(editor) {
        codeEditor = editor;
    }

    QSize sizeHint() const Q_DECL_OVERRIDE {
        return QSize(codeEditor->lineNumberAreaWidth(), 0);
    }

protected:
    void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE {
        codeEditor->lineNumberAreaPaintEvent(event);
    }

private:
    CodeEditor *codeEditor;
};

} // namespace Qt
} // namespace MG

#endif // MG_QT_LINENUMBERAREA_HPP
