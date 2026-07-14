#ifndef POPUPWIDGET_H
#define POPUPWIDGET_H
#include <QWidget>
#include <QVBoxLayout>
#include <QListWidget>
#include "WordEntry.h"

class PopupWidget : public QWidget {
    Q_OBJECT
public:
    explicit PopupWidget(QWidget *parent = nullptr);
    void setWords(const QVector<WordEntry> &words);
    void showPopup(const QPoint &pos);
    void hidePopup();
signals:
    void wordSelected(const QString &word);
private:
    QListWidget *m_listWidget;
};
#endif