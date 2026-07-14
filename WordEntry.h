#ifndef WORDENTRY_H
#define WORDENTRY_H
#include <QString>
#include <QVector>
struct WordEntry {
    QString english;
    QVector<QString> russian;
};
#endif