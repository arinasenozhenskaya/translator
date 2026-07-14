#ifndef DICTIONARY_H
#define DICTIONARY_H
#include <QMap>
#include "WordEntry.h"
class Dictionary {
public:
    Dictionary();
    bool load(const QString &fileName);
    QVector<WordEntry> search(const QString &prefix) const;
    const WordEntry *find(const QString &word) const;
private:
    QMap<QString, WordEntry> m_words;
};
#endif