// SPDX-License-Identifier: GPL-3.0-only
#include "Material3Theme.h"

#include <QObject>

QString Material3Theme::id()
{
    return QStringLiteral("material3");
}

QString Material3Theme::name()
{
    return QObject::tr("Material 3");
}

QString Material3Theme::tooltip()
{
    return QObject::tr("Mrism3's built-in Material Design 3 appearance.");
}

bool Material3Theme::hasStyleSheet()
{
    return true;
}

QPalette Material3Theme::colorScheme()
{
    QPalette palette;
    const QColor window("#141218");
    const QColor surface("#1D1B20");
    const QColor surfaceContainer("#211F26");
    const QColor text("#E6E0E9");
    const QColor primary("#D0BCFF");
    const QColor outline("#49454F");

    palette.setColor(QPalette::Window, window);
    palette.setColor(QPalette::WindowText, text);
    palette.setColor(QPalette::Base, surface);
    palette.setColor(QPalette::AlternateBase, surfaceContainer);
    palette.setColor(QPalette::ToolTipBase, surfaceContainer);
    palette.setColor(QPalette::ToolTipText, text);
    palette.setColor(QPalette::Text, text);
    palette.setColor(QPalette::Button, surfaceContainer);
    palette.setColor(QPalette::ButtonText, text);
    palette.setColor(QPalette::BrightText, QColor("#F2B8B5"));
    palette.setColor(QPalette::Link, primary);
    palette.setColor(QPalette::Highlight, primary);
    palette.setColor(QPalette::HighlightedText, QColor("#381E72"));
    palette.setColor(QPalette::PlaceholderText, QColor("#938F99"));
    palette.setColor(QPalette::Mid, outline);
    palette.setColor(QPalette::Dark, window);
    palette.setColor(QPalette::Light, QColor("#36343A"));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double Material3Theme::fadeAmount()
{
    return 0.35;
}

QColor Material3Theme::fadeColor()
{
    return QColor("#141218");
}

QString Material3Theme::appStyleSheet()
{
    return QStringLiteral(R"(
        QWidget {
            color: #E6E0E9;
            selection-background-color: #D0BCFF;
            selection-color: #381E72;
        }
        QMainWindow, QDialog {
            background-color: #141218;
        }
        QMenuBar, QMenu {
            background-color: #1D1B20;
            color: #E6E0E9;
            border: 1px solid #49454F;
            padding: 4px;
        }
        QMenu::item {
            padding: 7px 28px;
            border-radius: 8px;
        }
        QMenu::item:selected {
            background-color: #36313F;
        }
        QToolBar {
            background-color: #1D1B20;
            border: none;
            spacing: 6px;
            padding: 6px;
        }
        QToolButton, QPushButton {
            background-color: #36343A;
            color: #E6E0E9;
            border: 1px solid transparent;
            border-radius: 18px;
            padding: 7px 14px;
            min-height: 20px;
        }
        QToolButton:hover, QPushButton:hover {
            background-color: #49454F;
        }
        QToolButton:pressed, QPushButton:pressed {
            background-color: #625B71;
        }
        QToolButton:checked, QPushButton:checked {
            background-color: #4F4565;
            color: #EADDFF;
        }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit,
        QTimeEdit, QTextEdit, QPlainTextEdit {
            background-color: #211F26;
            color: #E6E0E9;
            border: 1px solid #49454F;
            border-radius: 10px;
            padding: 7px 9px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus,
        QDoubleSpinBox:focus, QTextEdit:focus, QPlainTextEdit:focus {
            border: 2px solid #D0BCFF;
            padding: 6px 8px;
        }
        QAbstractItemView {
            background-color: #1D1B20;
            alternate-background-color: #211F26;
            color: #E6E0E9;
            selection-background-color: #4F4565;
            selection-color: #EADDFF;
            border: 1px solid #49454F;
            outline: 0;
        }
        QHeaderView::section {
            background-color: #211F26;
            color: #CAC4D0;
            border: none;
            padding: 7px;
        }
        QGroupBox {
            border: 1px solid #49454F;
            border-radius: 12px;
            margin-top: 12px;
            padding: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 5px;
        }
        QStatusBar {
            background-color: #1D1B20;
            border-top: 1px solid #36343A;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 10px;
            margin: 2px;
        }
        QScrollBar::handle:vertical {
            background: #49454F;
            border-radius: 5px;
            min-height: 28px;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
        QToolTip {
            background-color: #36343A;
            color: #E6E0E9;
            border: 1px solid #625B71;
            border-radius: 8px;
            padding: 5px 8px;
        }
    )");
}
