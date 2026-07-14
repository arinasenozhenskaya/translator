#include "Dictionary.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>

Dictionary::Dictionary() {}

bool Dictionary::load(const QString &fileName) {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList parts = in.readLine().split(QRegularExpression("\\t;\\t"));
        if (parts.size() < 2) continue;
        WordEntry w; w.english = parts[0].trimmed().toLower();
        w.russian = parts[1].split(',');
        m_words.insert(w.english, w);
    }
    return true;
}

const WordEntry* Dictionary::find(const QString &word) const {
    auto it = m_words.find(word.toLower());
    return (it != m_words.end()) ? &it.value() : nullptr;
}

QVector<WordEntry> Dictionary::search(const QString &prefix) const {
    QVector<WordEntry> res;
    for (auto it = m_words.lowerBound(prefix); it != m_words.end() && it.key().startsWith(prefix); ++it)
        res.push_back(it.value());
    return res;
}