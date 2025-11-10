#ifndef CODEEDITOR_H
#define CODEEDITOR_H

#include <QPlainTextEdit>
#include <QWidget>

class LineNumberArea;

class CodeEditor : public QPlainTextEdit
{
	Q_OBJECT
public:
	explicit CodeEditor(QWidget *parent = nullptr);

	int lineNumberAreaWidth() const;
	void setLineNumberVisible(bool visible);
	bool isLineNumberVisible() const { return lineNumbersVisible; }

	// 供行号区调用
	void lineNumberAreaPaintEvent(QPaintEvent *event);

protected:
	void resizeEvent(QResizeEvent *event) override;

private slots:
	void updateLineNumberAreaWidth(int newBlockCount);
	void highlightCurrentLine();
	void updateLineNumberArea(const QRect &rect, int dy);

private:
	QWidget *lineNumberArea{nullptr};
	bool lineNumbersVisible{true};
};

// 简单的行号子窗口，实际绘制在 CodeEditor 内完成
class LineNumberArea : public QWidget
{
public:
	explicit LineNumberArea(CodeEditor *editor)
	    : QWidget(editor), codeEditor(editor) {}

	QSize sizeHint() const override;

protected:
	void paintEvent(QPaintEvent *event) override;

private:
	CodeEditor *codeEditor;
};

#endif // CODEEDITOR_H


