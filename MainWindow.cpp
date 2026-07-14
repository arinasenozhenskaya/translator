#include "MainWindow.h"
#include <QApplication>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);
    layout->setContentsMargins(20, 20, 20, 20);

    englishEdit = new QTextEdit(this);
    QPushButton *transBtn = new QPushButton("Перевести предложение", this);

    layout->addWidget(englishEdit);
    layout->addWidget(transBtn);
    setCentralWidget(central);

    popup = new PopupWidget(this);
    dictionary.load("dictionary.txt");

    applyStyles();

    connect(englishEdit, &QTextEdit::textChanged, this, &MainWindow::onTextChanged);
    connect(transBtn, &QPushButton::clicked, this, &MainWindow::translateSentence);
    connect(popup, &PopupWidget::wordSelected, this, &MainWindow::insertWord);
}

void MainWindow::applyStyles() {
    qApp->setStyleSheet(R"(
        QMainWindow { background-color: #1e1e1e; }
        QTextEdit { background-color: #252526; color: #f70586; border: 1px solid #3c3c3c; border-radius: 8px; padding: 10px; font-size: 14px; }
        QPushButton { background-color: #f72d99; color: white; border: none; border-radius: 5px; padding: 10px; font-weight: bold; }
        QPushButton:hover { background-color: #f70586; }
    )");
}

void MainWindow::onTextChanged() {
    QTextCursor cursor = englishEdit->textCursor();
    cursor.select(QTextCursor::WordUnderCursor);
    QString word = cursor.selectedText().trimmed();

    if (word.length() < 2) { popup->hidePopup(); return; }

    auto results = dictionary.search(word);
    if(!results.isEmpty()) {
        popup->setWords(results);
        popup->showPopup(englishEdit->mapToGlobal(englishEdit->cursorRect().bottomLeft()));
    } else {
        popup->hidePopup();
    }
}



void MainWindow::insertWord(const QString &word) {
    QTextCursor cursor = englishEdit->textCursor();
    cursor.select(QTextCursor::WordUnderCursor);
    cursor.insertText(word + " ");
    popup->hidePopup();
}

void MainWindow::translateSentence() {
    QString sentence = englishEdit->toPlainText();
    QStringList words = sentence.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    QString translated;
    for (const QString &w : words) {
        const WordEntry *entry = dictionary.find(w);
        translated += (entry ? entry->russian.first() : w) + " ";
    }
    englishEdit->append(translated);
}