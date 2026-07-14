#include "PopupWidget.h"
#include <QGraphicsDropShadowEffect>

PopupWidget::PopupWidget(QWidget *parent) : QWidget(parent) {
    setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_listWidget = new QListWidget(this);
    m_listWidget->setStyleSheet("QListWidget { background-color: #2b2b2b; color: white; border: 1px solid #444; border-radius: 5px; }"
                                "QListWidget::item { padding: 8px; }"
                                "QListWidget::item:selected { background-color: #007acc; }");

    layout->addWidget(m_listWidget);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setColor(QColor(0, 0, 0, 160));
    setGraphicsEffect(shadow);

    connect(m_listWidget, &QListWidget::itemClicked, [this](QListWidgetItem *item) {
        emit wordSelected(item->data(Qt::UserRole).toString());
    });
}

void PopupWidget::setWords(const QVector<WordEntry> &words) {
    m_listWidget->clear();
    for(const auto &w : words) {
        QListWidgetItem *item = new QListWidgetItem(w.english + " — " + w.russian.first(), m_listWidget);
        item->setData(Qt::UserRole, w.english);
    }
}

void PopupWidget::showPopup(const QPoint &pos) { move(pos); resize(250, 150); show(); }
void PopupWidget::hidePopup() { hide(); }