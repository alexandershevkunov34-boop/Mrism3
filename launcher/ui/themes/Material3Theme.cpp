// SPDX-License-Identifier: GPL-3.0-only
#include "Material3Theme.h"

#include <QObject>
#include <QColor>
#include <QApplication>
#include <QDialog>
#include <QEvent>
#include <QGraphicsOpacityEffect>
#include <QPointer>
#include <QPropertyAnimation>
#include <QEasingCurve>

#include "Application.h"
#include "settings/SettingsObject.h"

namespace {
class Material3DialogAnimationFilter final : public QObject {
   public:
    using QObject::QObject;

   protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() != QEvent::Show)
            return QObject::eventFilter(watched, event);

        auto* dialog = qobject_cast<QDialog*>(watched);
        if (!dialog)
            return QObject::eventFilter(watched, event);

        const bool hasMrism3Effect = dialog->property("_mrism3AnimationEffect").toBool();
        if (dialog->graphicsEffect() && !hasMrism3Effect)
            return QObject::eventFilter(watched, event);

        auto* settings = APPLICATION->settings();
        settings->getOrRegisterSetting("Material3AnimationsEnabled", true);
        settings->getOrRegisterSetting("Material3AnimationDuration", 180);
        if (!settings->get("Material3AnimationsEnabled").toBool())
            return QObject::eventFilter(watched, event);

        const int duration = settings->get("Material3AnimationDuration").toInt();
        if (duration <= 0)
            return QObject::eventFilter(watched, event);

        auto* effect = qobject_cast<QGraphicsOpacityEffect*>(dialog->graphicsEffect());
        if (!effect) {
            effect = new QGraphicsOpacityEffect(dialog);
            dialog->setGraphicsEffect(effect);
            dialog->setProperty("_mrism3AnimationEffect", true);
        }
        if (auto* previous = dialog->findChild<QPropertyAnimation*>(QStringLiteral("_mrism3DialogAnimation")))
            previous->stop();
        effect->setOpacity(0.0);
        auto* animation = new QPropertyAnimation(effect, "opacity", dialog);
        animation->setObjectName(QStringLiteral("_mrism3DialogAnimation"));
        animation->setDuration(duration);
        animation->setStartValue(0.0);
        animation->setEndValue(1.0);
        animation->setEasingCurve(QEasingCurve::OutCubic);
        animation->start(QAbstractAnimation::DeleteWhenStopped);
        return QObject::eventFilter(watched, event);
    }
};

QColor accentColor()
{
    auto* settings = APPLICATION->settings();
    settings->getOrRegisterSetting("Material3AccentColor", QStringLiteral("#6750A4"));
    const QColor configured(settings->get("Material3AccentColor").toString());
    return configured.isValid() ? configured : QColor(QStringLiteral("#6750A4"));
}

bool darkMode()
{
    auto* settings = APPLICATION->settings();
    settings->getOrRegisterSetting("Material3ColorScheme", QStringLiteral("dark"));
    return settings->get("Material3ColorScheme").toString() != QLatin1String("light");
}
}

void Material3Theme::apply(bool initial)
{
    ITheme::apply(initial);

    static QPointer<Material3DialogAnimationFilter> animationFilter;
    if (!animationFilter && qApp) {
        animationFilter = new Material3DialogAnimationFilter(qApp);
        qApp->installEventFilter(animationFilter);
    }
}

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
    const bool dark = darkMode();
    const QColor primary = accentColor();
    const QColor window = dark ? QColor("#141218") : QColor("#FFFBFE");
    const QColor surface = dark ? QColor("#1D1B20") : QColor("#FFFFFF");
    const QColor container = dark ? QColor("#211F26") : QColor("#F3EDF7");
    const QColor foreground = dark ? QColor("#E6E0E9") : QColor("#1D1B20");
    const QColor onPrimary = primary.lightness() > 150 ? QColor("#1D1B20") : QColor("#FFFFFF");

    QPalette palette;
    palette.setColor(QPalette::Window, window);
    palette.setColor(QPalette::WindowText, foreground);
    palette.setColor(QPalette::Base, surface);
    palette.setColor(QPalette::AlternateBase, container);
    palette.setColor(QPalette::ToolTipBase, container);
    palette.setColor(QPalette::ToolTipText, foreground);
    palette.setColor(QPalette::Text, foreground);
    palette.setColor(QPalette::Button, container);
    palette.setColor(QPalette::ButtonText, foreground);
    palette.setColor(QPalette::BrightText, QColor("#CF6679"));
    palette.setColor(QPalette::Link, primary);
    palette.setColor(QPalette::Highlight, primary);
    palette.setColor(QPalette::HighlightedText, onPrimary);
    palette.setColor(QPalette::PlaceholderText, dark ? QColor("#938F99") : QColor("#79747E"));
    palette.setColor(QPalette::Mid, dark ? QColor("#49454F") : QColor("#CAC4D0"));
    palette.setColor(QPalette::Dark, window);
    palette.setColor(QPalette::Light, container);
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

double Material3Theme::fadeAmount()
{
    return 0.35;
}

QColor Material3Theme::fadeColor()
{
    return darkMode() ? QColor("#141218") : QColor("#FFFBFE");
}

QString Material3Theme::appStyleSheet()
{
    const bool dark = darkMode();
    const QColor primary = accentColor();
    const QColor surface = dark ? QColor("#141218") : QColor("#FFFBFE");
    const QColor container = dark ? QColor("#211F26") : QColor("#F3EDF7");
    const QColor foreground = dark ? QColor("#E6E0E9") : QColor("#1D1B20");
    const QColor outline = dark ? QColor("#49454F") : QColor("#79747E");
    const QColor onPrimary = primary.lightness() > 150 ? QColor("#1D1B20") : QColor("#FFFFFF");

    return QString(R"(
        QWidget { color: %1; selection-background-color: %2; selection-color: %3; }
        QMainWindow, QDialog { background-color: %4; }
        QMenuBar, QMenu { background-color: %5; color: %1; border: 1px solid %6; padding: 4px; }
        QMenu::item { padding: 7px 28px; border-radius: 8px; }
        QMenu::item:selected { background-color: %7; }
        QToolBar { background-color: %5; border: none; spacing: 6px; padding: 6px; }
        QToolButton, QPushButton {
            background-color: %5; color: %1; border: 1px solid %6;
            border-radius: 18px; padding: 7px 14px; min-height: 20px;
        }
        QToolButton:hover, QPushButton:hover { border-color: %2; }
        QToolButton:pressed, QPushButton:pressed { background-color: %2; color: %3; }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit, QTimeEdit,
        QTextEdit, QPlainTextEdit {
            background-color: %5; color: %1; border: 1px solid %6;
            border-radius: 10px; padding: 7px 9px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus,
        QTextEdit:focus, QPlainTextEdit:focus { border: 2px solid %2; }
        QAbstractItemView {
            background-color: %4; alternate-background-color: %5; color: %1;
            selection-background-color: %7; selection-color: %1; border: 1px solid %6;
        }
        QHeaderView::section { background-color: %5; color: %1; border: none; padding: 7px; }
        QGroupBox { border: 1px solid %6; border-radius: 12px; margin-top: 12px; padding: 10px; }
        QStatusBar { background-color: %5; border-top: 1px solid %6; }
        QCheckBox, QRadioButton { spacing: 8px; }
        QCheckBox::indicator, QRadioButton::indicator {
            width: 18px; height: 18px; border: 2px solid %6; background-color: %5;
        }
        QCheckBox::indicator { border-radius: 5px; }
        QRadioButton::indicator { border-radius: 10px; }
        QCheckBox::indicator:checked, QRadioButton::indicator:checked {
            background-color: %2; border-color: %2;
        }
        QCheckBox::indicator:disabled, QRadioButton::indicator:disabled {
            border-color: %6; background-color: %4;
        }
        QSlider::groove:horizontal { height: 4px; background-color: %6; border-radius: 2px; }
        QSlider::sub-page:horizontal { background-color: %2; border-radius: 2px; }
        QSlider::handle:horizontal {
            width: 18px; height: 18px; margin: -7px 0;
            border-radius: 9px; background-color: %2; border: 2px solid %4;
        }
        QProgressBar {
            background-color: %5; color: %1; border: none; border-radius: 7px;
            text-align: center; min-height: 12px;
        }
        QProgressBar::chunk { background-color: %2; border-radius: 7px; }
        QTabWidget::pane { border: 1px solid %6; border-radius: 10px; padding: 4px; }
        QTabBar::tab {
            background-color: transparent; color: %1; padding: 8px 14px;
            margin: 2px; border-bottom: 2px solid transparent;
        }
        QTabBar::tab:selected { color: %2; border-bottom-color: %2; }
        QTabBar::tab:hover { background-color: %5; border-radius: 8px; }
        QScrollBar:vertical { width: 10px; background: transparent; margin: 2px; }
        QScrollBar:horizontal { height: 10px; background: transparent; margin: 2px; }
        QScrollBar::handle:vertical, QScrollBar::handle:horizontal {
            background-color: %6; border-radius: 5px; min-height: 28px; min-width: 28px;
        }
        QScrollBar::handle:hover { background-color: %2; }
        QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
        QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
        QToolTip { background-color: %5; color: %1; border: 1px solid %6; padding: 5px 8px; }
    )").arg(foreground.name(), primary.name(), onPrimary.name(), surface.name(),
            container.name(), outline.name(), primary.darker(125).name());
}
