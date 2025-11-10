#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include "codeeditor.h"
#include <QMenu>
#include <QToolBar>
#include <QAction>
#include <QDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QPushButton>
#include <QLabel>
#include <QCloseEvent>
#include <QClipboard>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

	// central editor
	CodeEditor *plainTextEdit;

    // menus and toolbar
    QMenu *fileMenu;
    QMenu *editMenu;
    QMenu *formatMenu;
    QMenu *viewMenu;
    QMenu *helpMenu;
    QToolBar *mainToolBar;

    // actions
    QAction *actNew;
    QAction *actOpen;
    QAction *actSave;
    QAction *actSaveAs;
    QAction *actExit;

    QAction *actUndo;
    QAction *actRedo;
    QAction *actCut;
    QAction *actCopy;
    QAction *actPaste;
    QAction *actFind;
    QAction *actReplace;
    QAction *actSelectAll;

    QAction *actWordWrap;
    QAction *actToggleLineNumber;
    QAction *actFont;
    QAction *actFontColor;
    QAction *actBgColor;
    QAction *actEditorBgColor;

    QAction *actToggleToolBar;
    QAction *actToggleStatusBar;

    QAction *actAbout;

    void createActions();
    void createMenusAndToolBar();

private slots:
    void showAbout();
    void showFindDialog();
    void findNext();
    void findPrev();
    void showReplaceDialog();
    void replaceOne();
    void replaceAll();
    // file actions
    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();
    void updateEditActionStates();
    void updateStatusInfo();

private:
    // find dialog widgets
    QDialog *findDialog{nullptr};
    QLineEdit *findLineEdit{nullptr};
    QCheckBox *caseCheck{nullptr};
    QRadioButton *radioUp{nullptr};
    QRadioButton *radioDown{nullptr};
    QPushButton *btnFindNext{nullptr};
    QPushButton *btnCancel{nullptr};

    // replace dialog widgets
    QDialog *replaceDialog{nullptr};
    QLineEdit *replaceFindEdit{nullptr};
    QLineEdit *replaceWithEdit{nullptr};
    QCheckBox *replaceCaseCheck{nullptr};
    QRadioButton *replaceRadioUp{nullptr};
    QRadioButton *replaceRadioDown{nullptr};
    QPushButton *btnReplaceFindNext{nullptr};
    QPushButton *btnReplace{nullptr};
    QPushButton *btnReplaceAll{nullptr};
    QPushButton *btnReplaceCancel{nullptr};

    // file state
    QString currentFilePath;
    bool maybeSave();
    void updateWindowTitle();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QLabel *statusLengthLines{nullptr};
    QLabel *statusCursorPos{nullptr};
};
#endif // MAINWINDOW_H
