#ifndef SENTENCEPARSER_H
#define SENTENCEPARSER_H
#include <QStringList>
class SentenceParser {
public:
    SentenceParser();
    QStringList splitIntoWords(const QString &sentence);
};
#endif