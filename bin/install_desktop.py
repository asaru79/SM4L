#!/usr/bin/env python3
"""Install this checkout’s SOLIDWORKS launcher in the user application menu.

--platform makes the entry open the 3DEXPERIENCE platform through bin/open_platform.sh instead of starting
sldworks.exe directly. Use it on R2027x, where CAD refuses a direct start (docs/R2027X.md)."""
import os
import sys
from pathlib import Path

def desktop_entry(launcher, platform=False):
    value = str(launcher)
    if any(c in value for c in '\n\r'):
        raise ValueError('Launcher path must not contain newlines')
    for c in ('\\', '"', '`', '$'):
        value = value.replace(c, '\\'+c)
    value = value.replace('\\', '\\\\').replace('%', '%%')
    if platform:
        comment = 'Open the 3DEXPERIENCE platform to start SOLIDWORKS for Makers'
        startup = 'StartupNotify=false\n'
    else:
        comment = 'SOLIDWORKS Design Professional for Makers through Proton'
        startup = 'StartupNotify=true\nStartupWMClass=sldworks.exe\n'
    return f'''[Desktop Entry]
Type=Application
Name=SOLIDWORKS for Makers
Comment={comment}
Exec="{value}"
Icon=applications-engineering
Terminal=false
Categories=Graphics;Engineering;
''' + startup

if __name__ == '__main__':
    if sys.argv[1:] not in ([], ['--platform']):
        raise SystemExit('Usage: install_desktop.py [--platform]')
    platform = sys.argv[1:] == ['--platform']
    launcher = Path(__file__).resolve().with_name('open_platform.sh' if platform else 'launch_solidworks.sh')
    if not os.access(launcher, os.X_OK):
        raise SystemExit(f'Make {launcher.name} executable first')
    directory = Path(os.environ.get('XDG_DATA_HOME', Path.home()/'.local/share'))/'applications'
    directory.mkdir(parents=True, exist_ok=True)
    target = directory/'SM4L-solidworks.desktop'
    target.write_text(desktop_entry(launcher, platform))
    print(target)
