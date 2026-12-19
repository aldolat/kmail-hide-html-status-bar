// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <PimCommon/GenericPlugin>
#include <PimCommonAkonadi/GenericPluginInterface>

#include <QVariant>

class HideHtmlStatusBarPlugin : public PimCommon::GenericPlugin
{
    Q_OBJECT
public:
    explicit HideHtmlStatusBarPlugin(QObject *parent = nullptr, const QList<QVariant> & = {});
    ~HideHtmlStatusBarPlugin() override;

    [[nodiscard]] PimCommon::GenericPluginInterface *createInterface(QObject *parent = nullptr) override;
};
