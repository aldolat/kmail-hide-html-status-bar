# Hide HTML Status Bar for KMail

On the left of every message, KMail shows a narrow vertical bar, the **HTML
status bar**: it says "HTML Message" or "No HTML Message" and, when clicked,
switches the message between HTML and plain text.

If you never click it (for example because you switch with a toolbar button),
it is just wasted space. KMail no longer has an option to hide it: this plugin
does exactly that, and nothing else.

Once enabled, the bar disappears from the reading pane and from the separate
reader windows opened by double-clicking a message. Disable the plugin and it
comes back.

It works in KMail and in KMail inside Kontact.

> [!NOTE]
> Without the bar you lose its two functions: the indicator of whether the
> message is shown as HTML or as plain text, and the click to switch between
> them. To keep switching, add *Toggle HTML Display Mode* to the toolbar (see
> [Switching between HTML and plain text](#switching-between-html-and-plain-text)).

## Contents

- [Installation](#installation)
  - [From source (any distribution)](#from-source-any-distribution)
  - [Arch Linux](#arch-linux)
- [Usage](#usage)
  - [Enabling the plugin](#enabling-the-plugin)
  - [Switching between HTML and plain text](#switching-between-html-and-plain-text)
- [Uninstallation](#uninstallation)
- [Diagnostics](#diagnostics)
- [How this plugin was made](#how-this-plugin-was-made)
- [License](#license)

## Installation

The plugin is built against the KDE PIM libraries (KMail 26.08 or later).

> [!IMPORTANT]
> **Rebuild after every KMail / KDE PIM update.** The KDE PIM plugin interface
> is not stable between versions: if the plugin was built for an older version,
> KMail silently ignores it.

### From source (any distribution)

Build requirements:

- a C++ compiler with C++20 support (GCC or Clang) and `make`;
- CMake 3.22 or later;
- Extra CMake Modules (ECM) 6.10 or later;
- Qt 6.7 or later: Core, Widgets;
- KDE Frameworks 6.10 or later: CoreAddons;
- KDE PIM 26.08 or later: PimCommon (with its Akonadi part).

The development packages providing them are:

- Debian:
  ```sh
  sudo apt install build-essential cmake extra-cmake-modules qt6-base-dev \
      libkf6coreaddons-dev libakonadi-dev libpimcommon-dev
  ```
- Fedora:
  ```sh
  sudo dnf install gcc-c++ make cmake extra-cmake-modules qt6-qtbase-devel \
      kf6-kcoreaddons-devel akonadi-server-devel pimcommon-devel
  ```

Your distribution must ship KDE PIM 26.08 or later.

Then build and install. Run these commands from the root of the source tree
(the folder containing `README.md`), not from `src/`:

```sh
cmake -B build -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Then **restart KMail or Kontact**, so that it finds the new plugin, and enable
it (see [Enabling the plugin](#enabling-the-plugin)). Make sure KMail has really
quit (*File → Quit*, or Ctrl+Q): closing the window may leave it running in the
system tray.

### Arch Linux

A `PKGBUILD` is provided, so the plugin is managed by pacman like any other
package.

Build requirements:

- `base-devel` (provides `makepkg`, the compiler and `make`): it must already be
  installed, `makepkg -s` does not install it;
- build-only dependencies, installed automatically by `makepkg -s`: `cmake`,
  `extra-cmake-modules`;
- dependencies needed both to build and to run the plugin, also installed by
  `makepkg -s`: `kmail`, `pimcommon`, `akonadi`, `kcoreaddons`, `qt6-base`.

To build and install:

```sh
cd packaging/arch
makepkg -si
```

`-s` installs the missing build dependencies  
`-i` installs the package.

You can also add:  
`-c` to remove the build files afterwards  
`-f` to build again a version that was already built (for example after a KMail
/ KDE PIM update).

Then restart KMail or Kontact and enable the plugin, as described below.

`makepkg` also builds a second package, `kmail-hide-html-status-bar-debug`,
which contains only the debug symbols: it is not needed to use the plugin and is
useful only to analyse a crash (see [Diagnostics](#diagnostics)). With `-i` both
packages are installed. If you don't want the debug package, either install only
the main one:

```sh
makepkg -s
sudo pacman -U kmail-hide-html-status-bar-<version>-x86_64.pkg.tar.zst
```

or remove it afterwards with `sudo pacman -R kmail-hide-html-status-bar-debug`.

## Usage

### Enabling the plugin

The plugin is **disabled after installation**. To enable it:

1. Open *Settings → Configure KMail… → Plugins*.
2. In the *Tools Plugins* group, check *Hide HTML Status Bar for KMail*.
3. Click *OK*, then **restart KMail or Kontact** (*File → Quit*, or Ctrl+Q, and
   start it again).

The plugin has no settings: enabled means hidden, disabled means visible. Both
changes take effect after a restart.

### Switching between HTML and plain text

Without the bar, you can still switch a message between HTML and plain text
with KMail's own *Toggle HTML Display Mode* command:

1. Open *Settings → Configure Toolbars…*.
2. Make sure the main toolbar (`<kmmainwin>`) is selected in the list at the top.
3. Search for *Toggle HTML Display Mode*, move it to the toolbar with the arrow
   button (or drag it) and click *OK*.

In Kontact, do this while the Mail component is active. The separate reader
window has its own toolbar, configured in the same way from that window.

## Uninstallation

- **Arch Linux**:
  ```sh
  sudo pacman -R kmail-hide-html-status-bar
  ```
  Add `kmail-hide-html-status-bar-debug` to the command if the debug package is
  installed.
- **From source**: CMake has no uninstall command, but it records the installed
  files in `install_manifest.txt`, in the build directory. From the source
  directory:
  ```sh
  xargs -d '\n' sudo rm -v < build/install_manifest.txt
  ```
  If the build directory is gone, delete the plugin
  `kmail_hidehtmlstatusbarplugin.so` by hand, in the `pim6/kmail/mainview`
  folder of the Qt 6 plugins (for example
  `/usr/lib/qt6/plugins/pim6/kmail/mainview/` on Arch and Fedora,
  `/usr/lib/x86_64-linux-gnu/qt6/plugins/pim6/kmail/mainview/` on Debian).

Then **restart KMail or Kontact**.

The plugin has no configuration file of its own. KMail records whether it is
enabled in `~/.config/pimpluginsrc` (group `[GenericPlugin-kmail]`, lines
`kmailPluginEnabled` / `kmailPluginDisabled`); the reference is harmless once
the plugin is uninstalled. To remove it anyway, quit KMail first, then delete
`kmail_hidehtmlstatusbarplugin` from that line, keeping the other names.

## Diagnostics

If the bar is still visible with the plugin enabled, quit KMail or Kontact
completely (*File → Quit*), then start it from a terminal:

```sh
QT_LOGGING_RULES="org.kde.pim.kmail.hidehtmlstatusbar.debug=true" kontact
```

(use `kmail` instead of `kontact` if you run KMail on its own). You should see
`Watching for HTML status bars` at startup and `HTML status bar hidden` for
every reading pane and reader window. If the first line is missing, the plugin
was not loaded (not enabled, or built for another KDE PIM version); if only the
second is missing, KMail has probably changed the bar: please open an issue with
your KMail version.

If KMail crashes, `coredumpctl list kontact` (or `kmail`) shows the recorded
crashes and `coredumpctl info <PID>` shows the stack trace to attach to the bug
report. If it mentions `kmail_hidehtmlstatusbarplugin`, report the crash here,
not on bugs.kde.org. On Arch Linux, install the
`kmail-hide-html-status-bar-debug` package of the same version as the plugin
for a more readable stack trace.

## How this plugin was made

This plugin was developed with the help of an AI assistant (Claude, by
Anthropic). I defined what the plugin should do and how it should behave,
made the design decisions, tested every version in my own KMail and reviewed
the result; Claude wrote most of the code and the documentation under my
direction.

## License

GPL-2.0-or-later: GNU General Public License, version 2 or (at your option) any
later version. See [`LICENSE`](LICENSE) for the full text.
