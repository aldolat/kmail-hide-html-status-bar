# SPDX-License-Identifier: GPL-2.0-or-later

# Hide HTML Status Bar for KMail: a KMail main window plugin with no actions,
# which hides the HTML status bar (the vertical bar on the left of the message)
# in the reading pane and in the separate reader windows.
kcoreaddons_add_plugin(kmail_hidehtmlstatusbarplugin INSTALL_NAMESPACE pim6/kmail/mainview)
target_sources(kmail_hidehtmlstatusbarplugin PRIVATE
    hidehtmlstatusbarplugin.cpp
    hidehtmlstatusbarplugin.h
    hidehtmlstatusbarplugininterface.cpp
    hidehtmlstatusbarplugininterface.h
)
ecm_qt_declare_logging_category(kmail_hidehtmlstatusbarplugin
    HEADER hidehtmlstatusbar_debug.h
    IDENTIFIER HIDEHTMLSTATUSBAR_LOG
    CATEGORY_NAME org.kde.pim.kmail.hidehtmlstatusbar
)
target_link_libraries(kmail_hidehtmlstatusbarplugin
    Qt6::Widgets
    KF6::CoreAddons
    KPim6::PimCommon
    KPim6::PimCommonAkonadi
)
