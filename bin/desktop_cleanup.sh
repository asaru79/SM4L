#!/usr/bin/env bash
# Close the SOLIDWORKS Desktop Launcher (SWXDesktopLauncher.exe) and its WebView2 after a CAD session ends. On R2027x it often
# stays open under Wine after it has started CAD, and while it lingers the next Open from the browser can stall (docs/R2027X.md).
# Meant for a login unit. It only acts after it has seen sldworks.exe run and then exit; it never touches a running CAD.
set -uo pipefail
root="$(dirname -- "$(realpath -- "$0")")"
export SOLIDWORKS_PROTON_STATE="${SOLIDWORKS_PROTON_STATE:-${XDG_DATA_HOME:-$HOME/.local/share}/solidworks-proton}"
export PROTONPATH="${PROTONPATH:-$HOME/.local/share/Steam/compatibilitytools.d/UMU-Proton-10.0-4}"
export WINEDEBUG=-all
taskkill="$SOLIDWORKS_PROTON_STATE/prefix/pfx/drive_c/windows/system32/taskkill.exe"
interval="${SM4L_CLEANUP_INTERVAL:-10}" grace="${SM4L_CLEANUP_GRACE:-20}"
# ps truncates comm to 15 characters.
running() { ps -u "$(id -u)" -o comm= | grep -qx -- "$1"; }
seen=0
while sleep "$interval"; do
  if running sldworks.exe; then seen=1; continue; fi
  (( seen )) || continue
  sleep "$grace"
  running sldworks.exe && continue
  seen=0
  running SWXDesktopLaunc || running msedgewebview2. || continue
  echo "CAD has exited; closing the Desktop Launcher and WebView2"
  # Wine's own taskkill ends them through the prefix's server, so their windows go away with them.
  for image in SWXDesktopLauncher.exe msedgewebview2.exe; do
    timeout 60 "$root/launch_proton.sh" --oneshot "$taskkill" /F /T /IM "$image" >/dev/null 2>&1 || true
  done
done
