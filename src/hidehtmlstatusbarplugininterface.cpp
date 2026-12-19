// SPDX-License-Identifier: GPL-2.0-or-later
#include "hidehtmlstatusbarplugininterface.h"
#include "hidehtmlstatusbar_debug.h"

#include <QApplication>
#include <QEvent>
#include <QWidget>

namespace
{
// Class name of the bar (messagelib, messageviewer/src/widgets/htmlstatusbar.h).
// Matched by name, so the plugin does not depend on messagelib: if KDE renames
// the class, the bar is simply no longer hidden.
constexpr auto kStatusBarClass = "MessageViewer::HtmlStatusBar";
constexpr auto kHiddenProperty = "_kmail_hidehtmlstatusbar_hidden";
}

HideHtmlStatusBarPluginInterface::HideHtmlStatusBarPluginInterface(QObject *parent)
    : PimCommon::GenericPluginInterface(parent)
{
}

HideHtmlStatusBarPluginInterface::~HideHtmlStatusBarPluginInterface()
{
    // This object belongs to a static singleton and may outlive the
    // application object: remove the filter only if it still exists.
    if (mWatching && qApp) {
        qApp->removeEventFilter(this);
    }
}

void HideHtmlStatusBarPluginInterface::createAction(KActionCollection *ac)
{
    Q_UNUSED(ac)
    if (mWatching || !qApp) {
        return;
    }
    mWatching = true;
    // Application-wide filter: catches the bar of the main reading pane and
    // of every separate reader window opened later.
    qApp->installEventFilter(this);
    // The reading pane may already exist and be polished: handle it now.
    const auto widgets = QApplication::allWidgets();
    for (QWidget *widget : widgets) {
        hideIfStatusBar(widget);
    }
    qCDebug(HIDEHTMLSTATUSBAR_LOG) << "Watching for HTML status bars";
}

void HideHtmlStatusBarPluginInterface::exec()
{
}

bool HideHtmlStatusBarPluginInterface::eventFilter(QObject *watched, QEvent *event)
{
    // Polish: right before the widget is shown for the first time.
    // Show: safety net, in case the bar was polished before we started.
    if ((event->type() == QEvent::Polish || event->type() == QEvent::Show) && watched->isWidgetType()) {
        hideIfStatusBar(static_cast<QWidget *>(watched));
    }
    return false;
}

void HideHtmlStatusBarPluginInterface::hideIfStatusBar(QWidget *widget)
{
    if (!widget->inherits(kStatusBarClass) || widget->property(kHiddenProperty).toBool()) {
        return;
    }
    // Not hide(): the viewer calls show() on the bar for every message.
    // A zero width survives that, and the bar's layout has no margins or
    // spacing, so no gap is left.
    widget->setFixedWidth(0);
    widget->setProperty(kHiddenProperty, true);
    qCDebug(HIDEHTMLSTATUSBAR_LOG) << "HTML status bar hidden:" << widget;
}

#include "moc_hidehtmlstatusbarplugininterface.cpp"
