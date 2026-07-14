#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include "Dictionary.h"
#include "PopupWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void onTextChanged();
    void insertWord(const QString &word);
    void translateSentence();
private:
    void applyStyles();
    QTextEdit *englishEdit;
    PopupWidget *popup;
    Dictionary dictionary;
};
#endif