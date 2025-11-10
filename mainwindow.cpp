#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMenuBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QStyle>
#include <QTextOption>
#include <QFontDialog>
#include <QColorDialog>
#include <QKeySequence>
#include <QMessageBox>
#include <QDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QStringConverter>
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // central widget with zero margins
    QWidget *central = new QWidget(this);
    QVBoxLayout *centralLayout = new QVBoxLayout(central);
    centralLayout->setContentsMargins(0, 0, 0, 0);
	plainTextEdit = new CodeEditor(central);
    centralLayout->addWidget(plainTextEdit);
    setCentralWidget(central);

    createActions();
    createMenusAndToolBar();

    // status bar permanent widgets
    statusLengthLines = new QLabel(this);
    statusCursorPos = new QLabel(this);
    statusBar()->addPermanentWidget(statusLengthLines);
    statusBar()->addPermanentWidget(statusCursorPos);
    connect(plainTextEdit, &QPlainTextEdit::textChanged, this, &MainWindow::updateStatusInfo);
    connect(plainTextEdit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusInfo);
    updateStatusInfo();
    statusBar()->showMessage(tr("就绪"), 1500);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::createActions()
{
    QStyle *s = style();

    actNew = new QAction(s->standardIcon(QStyle::SP_FileIcon), tr("新建(&N)"), this);
    actOpen = new QAction(s->standardIcon(QStyle::SP_DirOpenIcon), tr("打开(&O)"), this);
    actSave = new QAction(s->standardIcon(QStyle::SP_DialogSaveButton), tr("保存(&S)"), this);
    actSaveAs = new QAction(tr("另存为(&A)"), this);
    actNew->setShortcut(QKeySequence::New);
    actOpen->setShortcut(QKeySequence::Open);
    actSave->setShortcut(QKeySequence::Save);
    actExit = new QAction(tr("退出(&X)"), this);
    connect(actExit, &QAction::triggered, this, &QWidget::close);

    actUndo = new QAction(s->standardIcon(QStyle::SP_ArrowBack), tr("撤销"), this);
    actRedo = new QAction(s->standardIcon(QStyle::SP_ArrowForward), tr("恢复"), this);
    actCut = new QAction(tr("剪切"), this);
    actCopy = new QAction(tr("复制"), this);
    actPaste = new QAction(tr("粘贴"), this);
    actFind = new QAction(tr("查找"), this);
    actFind->setShortcut(QKeySequence::Find);
    actReplace = new QAction(tr("替换"), this);
    actReplace->setShortcut(QKeySequence::Replace);
    actSelectAll = new QAction(tr("全选"), this);
    actUndo->setShortcut(QKeySequence::Undo);
    actRedo->setShortcut(QKeySequence::Redo);
    actCut->setShortcut(QKeySequence::Cut);
    actCopy->setShortcut(QKeySequence::Copy);
    actPaste->setShortcut(QKeySequence::Paste);
    actSelectAll->setShortcut(QKeySequence::SelectAll);

    // connect edit actions to editor where reasonable
    connect(actUndo, &QAction::triggered, plainTextEdit, &QPlainTextEdit::undo);
    connect(actRedo, &QAction::triggered, plainTextEdit, &QPlainTextEdit::redo);
    connect(actCut, &QAction::triggered, plainTextEdit, &QPlainTextEdit::cut);
    connect(actCopy, &QAction::triggered, plainTextEdit, &QPlainTextEdit::copy);
    connect(actPaste, &QAction::triggered, plainTextEdit, &QPlainTextEdit::paste);
    connect(actSelectAll, &QAction::triggered, plainTextEdit, &QPlainTextEdit::selectAll);

    actWordWrap = new QAction(tr("自动换行"), this);
    actWordWrap->setCheckable(true);
    actWordWrap->setChecked(true);
    connect(actWordWrap, &QAction::toggled, this, [this](bool on) {
        plainTextEdit->setWordWrapMode(on ? QTextOption::WrapAtWordBoundaryOrAnywhere
                                          : QTextOption::NoWrap);
    });

	actToggleLineNumber = new QAction(tr("显示行号"), this);
	actToggleLineNumber->setCheckable(true);
	actToggleLineNumber->setChecked(true);
	connect(actToggleLineNumber, &QAction::toggled, this, [this](bool on) {
		static_cast<CodeEditor*>(plainTextEdit)->setLineNumberVisible(on);
	});

    actFont = new QAction(tr("字体"), this);
    connect(actFont, &QAction::triggered, this, [this]() {
        bool ok = false;
        QFont f = QFontDialog::getFont(&ok, plainTextEdit->font(), this);
        if (ok) plainTextEdit->setFont(f);
    });

    actFontColor = new QAction(tr("字体颜色"), this);
    connect(actFontColor, &QAction::triggered, this, [this]() {
        QColor c = QColorDialog::getColor(plainTextEdit->palette().color(QPalette::Text), this);
        if (c.isValid()) {
            QPalette p = plainTextEdit->palette();
            p.setColor(QPalette::Text, c);
            plainTextEdit->setPalette(p);
        }
    });

    actBgColor = new QAction(tr("字体背景色"), this);
    connect(actBgColor, &QAction::triggered, this, [this]() {
        QColor c = QColorDialog::getColor(plainTextEdit->palette().color(QPalette::Base), this);
        if (c.isValid()) {
            QPalette p = plainTextEdit->palette();
            p.setColor(QPalette::Base, c);
            plainTextEdit->setPalette(p);
        }
    });

    actEditorBgColor = new QAction(tr("编辑器背景色"), this);
    connect(actEditorBgColor, &QAction::triggered, this, [this]() {
        QColor c = QColorDialog::getColor(palette().color(QPalette::Window), this);
        if (c.isValid()) {
            QPalette p = palette();
            p.setColor(QPalette::Window, c);
            setPalette(p);
        }
    });

    actToggleToolBar = new QAction(tr("工具栏"), this);
    actToggleToolBar->setCheckable(true);
    actToggleToolBar->setChecked(true);

    actToggleStatusBar = new QAction(tr("状态栏"), this);
    actToggleStatusBar->setCheckable(true);
    actToggleStatusBar->setChecked(true);

    actAbout = new QAction(tr("关于(&A)"), this);
    connect(actAbout, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::createMenusAndToolBar()
{
    // Menus
    fileMenu = menuBar()->addMenu(tr("文件(&F)"));
    fileMenu->addAction(actNew);
    fileMenu->addAction(actOpen);
    fileMenu->addAction(actSave);
    fileMenu->addAction(actSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(actExit);

    editMenu = menuBar()->addMenu(tr("编辑(&E)"));
    editMenu->addAction(actUndo);
    editMenu->addAction(actRedo);
    editMenu->addSeparator();
    editMenu->addAction(actCut);
    editMenu->addAction(actCopy);
    editMenu->addAction(actPaste);
    editMenu->addSeparator();
    editMenu->addAction(actFind);
    editMenu->addAction(actReplace);
    editMenu->addSeparator();
    editMenu->addAction(actSelectAll);

    formatMenu = menuBar()->addMenu(tr("格式(&O)"));
    formatMenu->addAction(actWordWrap);
    formatMenu->addAction(actToggleLineNumber);
    formatMenu->addSeparator();
    formatMenu->addAction(actFont);
    formatMenu->addAction(actFontColor);
    formatMenu->addAction(actBgColor);
    formatMenu->addAction(actEditorBgColor);

    viewMenu = menuBar()->addMenu(tr("查看(&V)"));
    viewMenu->addAction(actToggleToolBar);
    viewMenu->addAction(actToggleStatusBar);

    helpMenu = menuBar()->addMenu(tr("帮助(&H)"));
    helpMenu->addAction(actAbout);

    // Tool bar
    mainToolBar = addToolBar(tr("工具栏"));
    mainToolBar->addAction(actNew);
    mainToolBar->addAction(actOpen);
    mainToolBar->addAction(actSave);
    mainToolBar->addSeparator();
    mainToolBar->addAction(actUndo);
    mainToolBar->addAction(actRedo);
    mainToolBar->addSeparator();
    mainToolBar->addAction(actCut);
    mainToolBar->addAction(actCopy);
    mainToolBar->addAction(actPaste);

    // toggle view
    connect(actToggleToolBar, &QAction::toggled, this, [this](bool on) { mainToolBar->setVisible(on); });
    connect(actToggleStatusBar, &QAction::toggled, this, [this](bool on) { statusBar()->setVisible(on); });

    // find dialog
    connect(actFind, &QAction::triggered, this, &MainWindow::showFindDialog);
    // replace dialog
    connect(actReplace, &QAction::triggered, this, &MainWindow::showReplaceDialog);

    // file actions
    connect(actNew, &QAction::triggered, this, &MainWindow::newFile);
    connect(actOpen, &QAction::triggered, this, &MainWindow::openFile);
    connect(actSave, &QAction::triggered, this, &MainWindow::saveFile);
    connect(actSaveAs, &QAction::triggered, this, &MainWindow::saveFileAs);

    connect(plainTextEdit->document(), &QTextDocument::modificationChanged, this, [this](bool){
        updateWindowTitle();
    });

    // dynamic enablement for edit actions
    connect(plainTextEdit, &QPlainTextEdit::copyAvailable, actCut, &QAction::setEnabled);
    connect(plainTextEdit, &QPlainTextEdit::copyAvailable, actCopy, &QAction::setEnabled);
    connect(plainTextEdit->document(), &QTextDocument::undoAvailable, actUndo, &QAction::setEnabled);
    connect(plainTextEdit->document(), &QTextDocument::redoAvailable, actRedo, &QAction::setEnabled);
    connect(QApplication::clipboard(), &QClipboard::dataChanged, this, &MainWindow::updateEditActionStates);
    updateEditActionStates();
    updateWindowTitle();
}

void MainWindow::showAbout()
{
    const QString title = tr("小牛文本编辑");
    const QString body = tr(
        "<div style='font-size:28px; font-weight:600; margin-bottom:8px;'>小牛文本编辑</div>"
        "<div style='margin:6px 0;'>开发者：洪力</div>"
        "<div style='margin:6px 0;'>学号：2023414290214</div>"
        "<div style='margin:6px 0;'>email：430445330@qq.com</div>"
        "<div style='margin-top:12px; color:#555;'>V1.0 build 2025/11/3</div>");

    QMessageBox aboutBox(this);
    aboutBox.setWindowTitle(tr("关于"));
    aboutBox.setIcon(QMessageBox::Information);
    aboutBox.setText(body);
    aboutBox.setStandardButtons(QMessageBox::Ok);
    aboutBox.exec();
}

void MainWindow::showFindDialog()
{
    if (!findDialog) {
        findDialog = new QDialog(this);
        findDialog->setWindowTitle(tr("查找"));
        findDialog->setModal(true);

        QLabel *label = new QLabel(tr("查找目标:"), findDialog);
        findLineEdit = new QLineEdit(findDialog);
        btnFindNext = new QPushButton(tr("查找下一个(&F)"), findDialog);
        btnCancel = new QPushButton(tr("取消"), findDialog);

        caseCheck = new QCheckBox(tr("区分大小写"), findDialog);
        QGroupBox *directionGroup = new QGroupBox(tr("方向"), findDialog);
        radioUp = new QRadioButton(tr("向上(&U)"), directionGroup);
        radioDown = new QRadioButton(tr("向下(&D)"), directionGroup);
        radioDown->setChecked(true);

        QHBoxLayout *dirLayout = new QHBoxLayout(directionGroup);
        dirLayout->addWidget(radioUp);
        dirLayout->addWidget(radioDown);

        QGridLayout *grid = new QGridLayout(findDialog);
        grid->setContentsMargins(9, 9, 9, 9);
        grid->addWidget(label, 0, 0);
        grid->addWidget(findLineEdit, 0, 1);
        grid->addWidget(btnFindNext, 0, 2);
        grid->addWidget(directionGroup, 1, 1);
        grid->addWidget(caseCheck, 2, 0);
        grid->addWidget(btnCancel, 2, 2);

        connect(btnFindNext, &QPushButton::clicked, this, &MainWindow::findNext);
        connect(btnCancel, &QPushButton::clicked, findDialog, &QDialog::reject);
        connect(radioUp, &QRadioButton::toggled, this, [this](bool on){ if(on) findPrev(); });
        connect(findLineEdit, &QLineEdit::returnPressed, this, &MainWindow::findNext);
    }

    // prefill with current selection
    if (plainTextEdit->textCursor().hasSelection()) {
        findLineEdit->setText(plainTextEdit->textCursor().selectedText());
    }
    findLineEdit->setFocus();
    findLineEdit->selectAll();
    findDialog->show();
}

void MainWindow::findNext()
{
    const QString pattern = findLineEdit ? findLineEdit->text() : QString();
    if (pattern.isEmpty()) return;

    QTextDocument::FindFlags flags;
    if (caseCheck && caseCheck->isChecked()) flags |= QTextDocument::FindCaseSensitively;
    if (radioUp && radioUp->isChecked()) flags |= QTextDocument::FindBackward;

    const bool ok = plainTextEdit->find(pattern, flags);
    if (!ok) {
        // 若未找到，从头/尾循环一次
        QTextCursor c = plainTextEdit->textCursor();
        if (flags.testFlag(QTextDocument::FindBackward)) {
            c.movePosition(QTextCursor::End);
        } else {
            c.movePosition(QTextCursor::Start);
        }
        plainTextEdit->setTextCursor(c);
        if (!plainTextEdit->find(pattern, flags)) {
            statusBar()->showMessage(tr("未找到: %1").arg(pattern), 1500);
        }
    }
}

void MainWindow::findPrev()
{
    if (radioUp) radioUp->setChecked(true);
    if (radioDown) radioDown->setChecked(false);
    findNext();
}

void MainWindow::showReplaceDialog()
{
    if (!replaceDialog) {
        replaceDialog = new QDialog(this);
        replaceDialog->setWindowTitle(tr("替换"));
        replaceDialog->setModal(true);

        QLabel *lblFind = new QLabel(tr("查找目标:"), replaceDialog);
        replaceFindEdit = new QLineEdit(replaceDialog);
        btnReplaceFindNext = new QPushButton(tr("查找下一个(&F)"), replaceDialog);

        QLabel *lblWith = new QLabel(tr("替换为:"), replaceDialog);
        replaceWithEdit = new QLineEdit(replaceDialog);
        btnReplace = new QPushButton(tr("替换(&R)"), replaceDialog);

        replaceCaseCheck = new QCheckBox(tr("区分大小写"), replaceDialog);
        QGroupBox *directionGroup = new QGroupBox(tr("方向"), replaceDialog);
        replaceRadioUp = new QRadioButton(tr("向上(&U)"), directionGroup);
        replaceRadioDown = new QRadioButton(tr("向下(&D)"), directionGroup);
        replaceRadioDown->setChecked(true);

        btnReplaceAll = new QPushButton(tr("全部替换(&A)"), replaceDialog);
        btnReplaceCancel = new QPushButton(tr("取消"), replaceDialog);

        QHBoxLayout *dirLayout = new QHBoxLayout(directionGroup);
        dirLayout->addWidget(replaceRadioUp);
        dirLayout->addWidget(replaceRadioDown);

        QGridLayout *grid = new QGridLayout(replaceDialog);
        grid->setContentsMargins(9, 9, 9, 9);
        grid->addWidget(lblFind, 0, 0);
        grid->addWidget(replaceFindEdit, 0, 1);
        grid->addWidget(btnReplaceFindNext, 0, 2);
        grid->addWidget(lblWith, 1, 0);
        grid->addWidget(replaceWithEdit, 1, 1);
        grid->addWidget(btnReplace, 1, 2);
        grid->addWidget(directionGroup, 2, 1);
        grid->addWidget(replaceCaseCheck, 3, 0);
        grid->addWidget(btnReplaceAll, 3, 2);
        grid->addWidget(btnReplaceCancel, 4, 2);

        connect(btnReplaceFindNext, &QPushButton::clicked, this, &MainWindow::findNext);
        connect(btnReplace, &QPushButton::clicked, this, &MainWindow::replaceOne);
        connect(btnReplaceAll, &QPushButton::clicked, this, &MainWindow::replaceAll);
        connect(btnReplaceCancel, &QPushButton::clicked, replaceDialog, &QDialog::reject);
        connect(replaceFindEdit, &QLineEdit::returnPressed, this, &MainWindow::findNext);
    }

    // 预填充
    if (plainTextEdit->textCursor().hasSelection())
        replaceFindEdit->setText(plainTextEdit->textCursor().selectedText());
    replaceFindEdit->setFocus();
    replaceFindEdit->selectAll();
    replaceDialog->show();
}

void MainWindow::replaceOne()
{
    if (!replaceFindEdit) return;
    const QString needle = replaceFindEdit->text();
    const QString with = replaceWithEdit ? replaceWithEdit->text() : QString();
    if (needle.isEmpty()) return;

    QTextCursor cursor = plainTextEdit->textCursor();
    const Qt::CaseSensitivity cs = (replaceCaseCheck && replaceCaseCheck->isChecked())
                                       ? Qt::CaseSensitive
                                       : Qt::CaseInsensitive;
    bool selectionMatches = cursor.hasSelection() && cursor.selectedText().compare(needle, cs) == 0;
    if (!selectionMatches) {
        // 根据方向查找下一个匹配
        QTextDocument::FindFlags flags;
        if (replaceCaseCheck && replaceCaseCheck->isChecked()) flags |= QTextDocument::FindCaseSensitively;
        if (replaceRadioUp && replaceRadioUp->isChecked()) flags |= QTextDocument::FindBackward;
        if (!plainTextEdit->find(needle, flags)) return; // 没有匹配
        cursor = plainTextEdit->textCursor();
    }
    cursor.insertText(with);
}

void MainWindow::replaceAll()
{
    if (!replaceFindEdit) return;
    const QString needle = replaceFindEdit->text();
    const QString with = replaceWithEdit ? replaceWithEdit->text() : QString();
    if (needle.isEmpty()) return;

    // 从文首开始向下替换全部
    QTextCursor c = plainTextEdit->textCursor();
    c.movePosition(QTextCursor::Start);
    plainTextEdit->setTextCursor(c);

    QTextDocument::FindFlags flags;
    if (replaceCaseCheck && replaceCaseCheck->isChecked()) flags |= QTextDocument::FindCaseSensitively;

    int count = 0;
    while (plainTextEdit->find(needle, flags)) {
        QTextCursor cur = plainTextEdit->textCursor();
        cur.insertText(with);
        ++count;
    }
    statusBar()->showMessage(tr("已替换 %1 处").arg(count), 2000);
}

bool MainWindow::maybeSave()
{
    if (!plainTextEdit->document()->isModified()) return true;
    const QMessageBox::StandardButton ret = QMessageBox::warning(
        this, tr("保存修改"), tr("当前文件已修改，是否保存？"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Save);
    if (ret == QMessageBox::Save) {
        saveFile();
        return !plainTextEdit->document()->isModified();
    }
    if (ret == QMessageBox::Cancel) return false;
    return true;
}

void MainWindow::newFile()
{
    if (!maybeSave()) return;
    plainTextEdit->clear();
    currentFilePath.clear();
    plainTextEdit->document()->setModified(false);
    updateWindowTitle();
}

void MainWindow::openFile()
{
    if (!maybeSave()) return;
    const QString fileName = QFileDialog::getOpenFileName(this, tr("打开文件"));
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("打开失败"), file.errorString());
        return;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    const QString text = in.readAll();
    plainTextEdit->setPlainText(text);
    file.close();

    currentFilePath = fileName;
    plainTextEdit->document()->setModified(false);
    updateWindowTitle();
}

void MainWindow::saveFile()
{
    if (currentFilePath.isEmpty()) {
        saveFileAs();
        return;
    }
    QFile file(currentFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("保存失败"), file.errorString());
        return;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << plainTextEdit->toPlainText();
    file.close();

    plainTextEdit->document()->setModified(false);
    statusBar()->showMessage(tr("已保存"), 1500);
    updateWindowTitle();
}

void MainWindow::saveFileAs()
{
    const QString fileName = QFileDialog::getSaveFileName(this, tr("另存为"));
    if (fileName.isEmpty()) return;
    currentFilePath = fileName;
    saveFile();
}

void MainWindow::updateWindowTitle()
{
    QString name = currentFilePath.isEmpty() ? tr("未命名") : QFileInfo(currentFilePath).fileName();
    if (plainTextEdit->document()->isModified()) name += QLatin1String("*");
    setWindowTitle(QStringLiteral("%1 - 小牛文本编辑").arg(name));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::updateEditActionStates()
{
    const bool hasSelection = plainTextEdit->textCursor().hasSelection();
    actCut->setEnabled(hasSelection);
    actCopy->setEnabled(hasSelection);
    actUndo->setEnabled(plainTextEdit->document()->isUndoAvailable());
    actRedo->setEnabled(plainTextEdit->document()->isRedoAvailable());
    const QClipboard *cb = QApplication::clipboard();
    actPaste->setEnabled(cb && !cb->text().isEmpty());
}

void MainWindow::updateStatusInfo()
{
    const int length = plainTextEdit->document()->characterCount() - 1; // Qt counts extra char
    const int lines = plainTextEdit->document()->blockCount();
    if (statusLengthLines)
        statusLengthLines->setText(tr("length: %1   lines: %2").arg(length).arg(lines));

    QTextCursor c = plainTextEdit->textCursor();
    const int line = c.blockNumber() + 1;
    const int col = c.positionInBlock() + 1;
    if (statusCursorPos)
        statusCursorPos->setText(tr("Ln: %1   Col: %2").arg(line).arg(col));
}
