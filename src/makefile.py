#!/usr/bin/env python3
# =============================================================================
# GnuChanSoftwareCenter - build and install (Debian)
# -----------------------------------------------------------------------------
#     python3 makefile.py            build and install
#     python3 makefile.py build      compile only
#     python3 makefile.py run        compile and start on current display
#     python3 makefile.py uninstall  remove the binary and the desktop entry
#
# GnuChanSoftwareCenter is a C program built against X11. It is the GnuchanOS
# package manager frontend skeleton.
#
# Debian only, on purpose.
#
# License: GPL3
# =============================================================================

from __future__ import annotations

import ast
import os
import platform
import re
import shutil
import subprocess
import sys
from pathlib import Path

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.stderr.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

ROOT = Path(__file__).resolve().parent
BUILD = ROOT.parent.parent / "_temp" / "gcl_SOFTWARECENTER-build"

PROGRAM = "GnuChanSoftwareCenter"
BIN_DIR = Path("/usr/local/bin")
APPS_DIR = Path("/usr/share/applications")
DESKTOP_FILE = APPS_DIR / "gnuchansoftwarecenter.desktop"

CONFIG_SOURCE = ROOT / "config" / "config.conf"
CONFIG_DIR_NAME = "GnuChanSoftwareCenter"
CONFIG_FILE_NAME = "GnuChanSoftwareCenter.conf"
SETTINGS_FILE_NAME = "GnuChanSoftwareCenter.py"
VERSION_SOURCE = ROOT.parent / "version.txt"
VERSION_DIR = Path("/usr/local/share/gnuchanos/versions")

SOURCES = (
    "gnuchan_lang.c",
    "GnuChanSoftwareCenter.c",
)
HEADERS = (
    "gnuchan_lang.h",
)

ELEVATED_VARIABLE = "GNUCHANSOFTWARECENTER_ELEVATED"


def step(message: str) -> None:
    print(f"==> {message}", flush=True)


def detail(message: str) -> None:
    print(f"    {message}", flush=True)


def note(message: str) -> None:
    print(message, flush=True)


def run(command: list[str], capture: bool = False,
        environment: dict | None = None, cwd: Path | None = None):
    if capture:
        return subprocess.run(command, check=False, capture_output=True,
                              text=True, env=environment, cwd=cwd)
    return subprocess.run(command, check=False, text=True, env=environment,
                          cwd=cwd)


def apt_environment() -> dict:
    return {**os.environ, "DEBIAN_FRONTEND": "noninteractive"}


def is_root() -> bool:
    geteuid = getattr(os, "geteuid", None)
    return bool(geteuid is not None and geteuid() == 0)


def ensure_root() -> None:
    if is_root():
        return
    if os.environ.get(ELEVATED_VARIABLE) == "1":
        raise SystemExit("error: still not root after sudo")
    sudo = shutil.which("sudo")
    if sudo is None:
        raise SystemExit("error: this installs packages and writes /usr; run as root")
    step("Needs root; re-running through sudo")
    environment = dict(os.environ)
    environment[ELEVATED_VARIABLE] = "1"
    os.execvpe(sudo, [sudo, sys.executable,
                      str(Path(__file__).resolve()), *sys.argv[1:]],
               environment)


def is_debian() -> bool:
    return shutil.which("apt-get") is not None


def header_present(header: str, extra_includes: tuple[str, ...] = ()) -> bool:
    gcc = shutil.which("gcc")
    if gcc is None:
        return False
    command = [gcc, "-E", "-xc", "-"]
    for path in extra_includes:
        command += ["-I", path]
    result = subprocess.run(
        command, input=f"#include <{header}>\n",
        text=True, capture_output=True, check=False,
    )
    return result.returncode == 0


def missing_build_dependencies() -> list[str]:
    needed: list[str] = []
    if shutil.which("gcc") is None:
        needed.append("build-essential")
    if shutil.which("pkg-config") is None:
        needed.append("pkg-config")
    if not header_present("X11/Xlib.h"):
        needed.append("libx11-dev")
    return needed


def ensure_build_dependencies() -> None:
    needed = missing_build_dependencies()
    if not needed:
        return
    step("Installing the build dependencies")
    detail("missing: " + ", ".join(needed))
    run(["apt-get", "update", "-o", "Acquire::Retries=3"],
        capture=True, environment=apt_environment())
    command = ["apt-get", "install", "-y", "--no-install-recommends", *needed]
    detail("running: " + " ".join(command))
    if run(command, environment=apt_environment()).returncode != 0:
        raise SystemExit("error: apt-get could not install: " + ", ".join(needed))
    detail("installed: " + ", ".join(needed))


def x11_flags() -> tuple[list[str], list[str]]:
    pkg_config = shutil.which("pkg-config")
    if pkg_config is not None:
        cflags = run([pkg_config, "--cflags", "x11"], capture=True)
        libs = run([pkg_config, "--libs", "x11"], capture=True)
        if cflags.returncode == 0 and libs.returncode == 0:
            return cflags.stdout.split(), libs.stdout.split()
    return (["-I/usr/include"], ["-lX11"])


def check_sources() -> None:
    missing = [name for name in (*SOURCES, *HEADERS)
               if not (ROOT / name).is_file()]
    if missing:
        raise SystemExit("error: missing source files: " + ", ".join(missing))


def build() -> Path:
    check_sources()
    ensure_build_dependencies()
    BUILD.mkdir(parents=True, exist_ok=True)
    output = BUILD / PROGRAM

    cflags, libs = x11_flags()
    command = [
        "gcc", "-std=c99", "-Wall", "-Wextra", "-Wno-unused-parameter",
        "-O2", "-D_DEFAULT_SOURCE", "-pthread",
        "-I", str(ROOT),
        *cflags,
    ]
    command += [str(ROOT / name) for name in SOURCES]
    command += ["-o", str(output)]
    command += libs

    step("Building")
    if run(command, cwd=ROOT).returncode != 0:
        raise SystemExit("error: the build failed")
    detail(f"built {output}")
    return output


def desktop_entry() -> str:
    return "\n".join([
        "[Desktop Entry]",
        "Type=Application",
        "Name=GnuChan Software Center",
        "Comment=GnuchanOS package manager",
        f"Exec={BIN_DIR / PROGRAM}",
        f"TryExec={BIN_DIR / PROGRAM}",
        "Terminal=false",
        "Categories=System;PackageManager;",
        "Icon=system-software-install",
        "",
    ])


def invoking_user() -> tuple[Path, int, int] | None:
    name = os.environ.get("SUDO_USER")
    if not name:
        return None
    try:
        import pwd
        info = pwd.getpwnam(name)
        return Path(info.pw_dir), info.pw_uid, info.pw_gid
    except (ImportError, KeyError):
        return None


def install(binary: Path) -> None:
    step("Installing")
    version = read_source_version()
    BIN_DIR.mkdir(parents=True, exist_ok=True)
    APPS_DIR.mkdir(parents=True, exist_ok=True)

    target = BIN_DIR / PROGRAM
    staged = BIN_DIR / (PROGRAM + ".new")
    shutil.copyfile(binary, staged)
    staged.chmod(0o755)
    os.replace(str(staged), str(target))
    detail(f"installed {target}")

    temporary = APPS_DIR / "gnuchansoftwarecenter.desktop.new"
    temporary.write_text(desktop_entry(), encoding="utf-8")
    os.replace(str(temporary), str(DESKTOP_FILE))
    DESKTOP_FILE.chmod(0o644)
    detail(f"installed {DESKTOP_FILE}")

    install_version_record(version)
    install_config()


def read_source_version() -> str:
    if not VERSION_SOURCE.is_file():
        raise SystemExit(f"error: missing version file {VERSION_SOURCE}")
    version = VERSION_SOURCE.read_text(encoding="utf-8").strip()
    if re.fullmatch(r"[0-9]+\.[0-9]+(?:\.[0-9]+)?", version) is None:
        raise SystemExit(f"error: invalid version in {VERSION_SOURCE}: {version!r}")
    return version


def install_version_record(version: str) -> None:
    VERSION_DIR.mkdir(parents=True, exist_ok=True)
    target = VERSION_DIR / f"{PROGRAM}.txt"
    temporary = VERSION_DIR / f".{PROGRAM}.txt.new"
    temporary.write_text(version + "\n", encoding="utf-8")
    temporary.chmod(0o644)
    os.replace(temporary, target)
    detail(f"recorded installed version {version}")


def install_config() -> None:
    if not CONFIG_SOURCE.is_file():
        return
    user = invoking_user()
    if user is None:
        detail("skipped the config: no login user to install it for")
        return

    home, uid, gid = user
    directory = home / ".config" / CONFIG_DIR_NAME
    file_target = directory / CONFIG_FILE_NAME
    settings_target = directory / SETTINGS_FILE_NAME

    directory.mkdir(parents=True, exist_ok=True)
    if file_target.exists():
        detail(f"preserved existing settings at {file_target}")
    else:
        contents = (migrate_legacy_settings(settings_target)
                    if settings_target.is_file()
                    else CONFIG_SOURCE.read_text(encoding="utf-8"))
        try:
            with file_target.open("x", encoding="utf-8") as settings_file:
                settings_file.write(contents)
            detail(f"installed {file_target}")
        except FileExistsError:
            detail(f"preserved settings created during installation at {file_target}")

    if settings_target.exists():
        detail(f"preserved legacy settings at {settings_target}")

    file_target.chmod(0o600)
    try:
        os.chown(directory, uid, gid)
        os.chown(file_target, uid, gid)
    except OSError:
        pass


def read_settings_values(path: Path) -> dict[str, bool | str]:
    values: dict[str, bool | str] = {
        "Version": "0.3.0",
        "ShowInstalled": False,
        "CheckUpdates": True,
        "PackageManager": "apt",
        "RequireAuth": True,
        "Source": "apt",
    }
    assignment = re.compile(
        r"\b(Version|ShowInstalled|CheckUpdates|PackageManager|RequireAuth|Source)"
        r"\s*=\s*(\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|True|False)"
        r"(?=\s|,|\)|$)"
    )
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = line.split("#", 1)[0]
        for key, raw_value in assignment.findall(line):
            raw_value = raw_value.strip()
            if key in ("ShowInstalled", "CheckUpdates", "RequireAuth"):
                if raw_value in ("True", "False"):
                    values[key] = raw_value == "True"
            elif key in ("Version", "PackageManager", "Source"):
                try:
                    parsed = ast.literal_eval(raw_value)
                except (SyntaxError, ValueError):
                    continue
                if not isinstance(parsed, str):
                    continue
                if key == "Version" and re.fullmatch(r"\d+(?:\.\d+){1,2}", parsed):
                    values[key] = parsed
                elif key == "PackageManager" and parsed == "apt":
                    values[key] = parsed
                elif key == "Source" and parsed in ("apt", "flatpak"):
                    values[key] = parsed

    return values


def migrate_legacy_settings(path: Path) -> str:
    values = read_settings_values(path)

    lines = []
    for key, value in values.items():
        rendered = "True" if value is True else "False" if value is False else repr(value)
        lines.append(f"{key} = {rendered}")
    return "\n".join(lines) + "\n"


def uninstall() -> None:
    step("Uninstalling")
    for target in (BIN_DIR / PROGRAM, DESKTOP_FILE):
        if target.exists():
            target.unlink()
            detail(f"removed {target}")
    note(f"The settings under ~/.config/{CONFIG_DIR_NAME}/ were left alone.")


def run_program(binary: Path) -> int:
    if not os.environ.get("DISPLAY"):
        raise SystemExit("error: DISPLAY is not set, so there is no X server to run on")
    step("Starting on the current display")
    return run([str(binary)], cwd=ROOT).returncode


def main() -> int:
    if platform.system().lower() != "linux":
        raise SystemExit(
            f"error: GnuChanSoftwareCenter is a Debian X11 program; this is "
            f"{platform.system()}"
        )
    if not is_debian():
        raise SystemExit("error: this installs with apt-get and writes Debian's system "
                         "directories; it is Debian-only by design")

    action = sys.argv[1] if len(sys.argv) > 1 else "install"
    known = ("install", "build", "run", "uninstall")
    if action not in known:
        print(f"error: unknown action '{action}'", file=sys.stderr)
        print("usage: python3 makefile.py [" + "|".join(known) + "]", file=sys.stderr)
        return 2

    if action in ("install", "uninstall"):
        ensure_root()

    if action == "uninstall":
        uninstall()
        return 0

    if action == "build":
        binary = build()
        note(f"Built {binary}.")
        return 0

    if action == "run":
        return run_program(build())

    binary = build()
    install(binary)
    note("")
    note("GnuChanSoftwareCenter is installed. It is in the applications menu, and")
    note(f"{BIN_DIR / PROGRAM} runs it from a shell.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
