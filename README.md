# GnuChanSoftwareCenter

GnuChanSoftwareCenter is a Debian/X11 package browser and APT frontend. It
lists packages present in the local APT catalog, prioritizes desktop
applications and games over libraries in the default view, and provides
search and category filters, including **Fonts**.
The Fonts view is populated from Debian package section/tag metadata; it is
not a curated list, so it includes every font package available in the
configured APT catalog.

APT supplies dependency resolution and package downloads. The center supports
install, remove, update of an individual package, and a single **Check &
update** action that refreshes repository indexes before upgrading all
upgradable packages. APT operations use Polkit when authentication is enabled.
Installed package version, candidate version, description, maintainer,
homepage, and package sizes are shown when the local APT metadata provides
them. Install, remove, and update attempts are recorded in
`$XDG_STATE_HOME/GnuChanSoftwareCenter/history.log`, or
`~/.local/state/GnuChanSoftwareCenter/history.log` when `XDG_STATE_HOME` is
unset.

The package index is the configured local APT catalog; this application does
not invent package records or fetch a separate app-store catalog. A second
source selector can browse applications from configured Flatpak remotes when
the `flatpak` CLI is installed. APT and Flatpak actions run through a
single-worker queue, with status/progress text and a progress bar; APT update
actions include a one-button upgrade of all available system updates.

Flatpak remotes can be listed, added, or removed using the command-line
operations shown by `GnuChanSoftwareCenter --help`; remote management is not
yet available as an in-window editor. Debian APT metadata does not
consistently provide software licenses or screenshots, and this frontend has
no remote screenshot service. It does not provide a pause/cancel control for
an active package operation, an independent connectivity indicator, or
ratings/user reviews. Repository/source configuration for APT remains managed
by Debian's APT tools.

Category groups in the sidebar expand into scrollable subcategories, and the
package list shows each package's description in a fixed-height, scrollable
row. Graphics subcategories use Debian AppStream/Debtags metadata and recognize
common image editors and 3D applications. Language packs and spelling
dictionaries are grouped under Education > Languages.

Package details show whether Debian metadata identifies an application as
graphical, terminal-based, or a library/component. Games have separate
categories for complete game packages, game data/add-ons, and game launchers
(such as Lutris); a launcher is not classified as a playable game. Game entries
that depend on separate game data are labeled accordingly, and APT installs
declared dependencies with the game.

The GnuChan program updater compares GitHub `version.txt` with the version
recorded when that program was last installed. User configuration files are
preserved and are not used as the installed-version source, so updating a
program does not leave its displayed version stale. Only repositories with a
valid `version.txt` are included in the GnuChan update check.

GnuchanOS also ships a user-level systemd timer that checks Debian's refreshed
APT catalog and sends a desktop notification when the available update set
changes. The notification check does not install packages; updates remain
under the user's control in the Software Center.

Keyboard shortcuts: `Ctrl+F` focuses search, `Ctrl+I` opens Installed, and
`Ctrl+U` opens Updates.

Build on Debian with `python3 src/makefile.py build`. Run the focused tests
from the repository root with:

```sh
mkdir -p _temp
gcc -std=c99 -D_DEFAULT_SOURCE -Wall -Wextra -pthread -Isrc \
    tests/catalog_test.c src/gnuchan_lang.c -lX11 \
    -o _temp/catalog-test
_temp/catalog-test
apt-cache dumpavail | _temp/catalog-test --system-catalog
```
