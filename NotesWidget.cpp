// Copyright (C) 2026 Sean Moon
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "NotesWidget.h"

#include <QPlainTextEdit>

NotesWidget::NotesWidget(QObject* parent) : QObject(parent) {}

void NotesWidget::initialize(dashboard::WidgetContext* /*context*/) {}

QWidget* NotesWidget::createWidget(QWidget* parent) {
    auto* editor = new QPlainTextEdit(parent);
    editor->setPlaceholderText("Type a note...");
    editor->setPlainText(text_);
    editor->setStyleSheet(
        "QPlainTextEdit {"
        "  background-color: #15151f;"
        "  color: #c8cee8;"
        "  border: none;"
        "  font-size: 13px;"
        "  padding: 4px;"
        "}"
        "QScrollBar:vertical {"
        "  background: transparent; width: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #404060; border-radius: 3px; min-height: 20px;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }");

    // Keep text_ in sync so serialize() always reflects current content
    QObject::connect(editor, &QPlainTextEdit::textChanged, editor, [this, editor]() {
        text_ = editor->toPlainText();
    });

    return editor;
}

QJsonObject NotesWidget::serialize() const {
    return {{"text", text_}};
}

void NotesWidget::deserialize(const QJsonObject& data) {
    text_ = data["text"].toString();
}

dashboard::WidgetMetadata NotesWidget::metadata() const {
    return {
        .name        = "Notes",
        .version     = "1.0.0",
        .author      = "Dashboard",
        .description = "A simple sticky note",
        .minSize     = QSize(150, 100),
        .maxSize     = QSize(600, 800),
        .defaultSize = QSize(240, 200),
    };
}
