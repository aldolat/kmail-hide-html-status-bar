// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <PimCommonAkonadi/GenericPluginInterface>

class KActionCollection;
class QWidget;

// The plugin has no actions: it only watches the widgets of the application
// and hides every MessageViewer::HtmlStatusBar (main reading pane and separate
// reader windows) as soon as it gets polished.
class HideHtmlStatusBarPluginInterface : public PimCommon::GenericPluginInterface
{
    Q_OBJECT
public:
    explicit HideHtmlStatusBarPluginInterface(QObject *parent = nullptr);
    ~HideHtmlStatusBarPluginInterface() override;

    // Pure virtual in AbstractGenericPluginInterface: createAction() only
    // starts watching, exec() is never called (there are no actions).
    void createAction(KActionCollection *ac) override;
    void exec() override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    static void hideIfStatusBar(QWidget *widget);

    bool mWatching = false;
};
