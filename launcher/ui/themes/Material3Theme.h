// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include "FusionTheme.h"

// Mrism3's single built-in Material 3 visual system.
class Material3Theme final : public FusionTheme {
   public:
    void apply(bool initial) override;
    QString id() override;
    QString name() override;
    QString tooltip() override;
    bool hasStyleSheet() override;
    QString appStyleSheet() override;
    QPalette colorScheme() override;
    double fadeAmount() override;
    QColor fadeColor() override;
};
