// SPDX-License-Identifier: GPL-2.0-or-later
#include "hidehtmlstatusbarplugin.h"
#include "hidehtmlstatusbarplugininterface.h"

#include <KPluginFactory>

K_PLUGIN_CLASS_WITH_JSON(HideHtmlStatusBarPlugin, "kmail_hidehtmlstatusbarplugin.json")

HideHtmlStatusBarPlugin::HideHtmlStatusBarPlugin(QObject *parent, const QList<QVariant> &)
    : PimCommon::GenericPlugin(parent)
{
}

HideHtmlStatusBarPlugin::~HideHtmlStatusBarPlugin() = default;

PimCommon::GenericPluginInterface *HideHtmlStatusBarPlugin::createInterface(QObject *parent)
{
    return new HideHtmlStatusBarPluginInterface(parent);
}

#include "hidehtmlstatusbarplugin.moc"
#include "moc_hidehtmlstatusbarplugin.cpp"
