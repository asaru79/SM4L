#!/usr/bin/env bash
# One-click start for platforms where CAD only starts from the 3DEXPERIENCE compass (R2027x refuses a direct
# sldworks.exe start): make sure the Desktop Launcher answers on 127.0.0.1:20250, then open your platform in the
# dedicated Windows-identity Firefox profile. Click SOLIDWORKS in the compass from there.
# The platform URL comes from SOLIDWORKS_PLATFORM_URL or, for menu entries, the first line of
# ${XDG_CONFIG_HOME:-~/.config}/sm4l/platform-url. It stays on your machine; never commit it.
set -uo pipefail
root="$(dirname -- "$(realpath -- "$0")")"
export SOLIDWORKS_PROTON_STATE="${SOLIDWORKS_PROTON_STATE:-${XDG_DATA_HOME:-$HOME/.local/share}/solidworks-proton}"
url_file="${XDG_CONFIG_HOME:-$HOME/.config}/sm4l/platform-url"
profile="$SOLIDWORKS_PROTON_STATE/browser-windows-firefox"
port=http://127.0.0.1:20250/

fail() {
  echo "$1" >&2
  command -v notify-send >/dev/null && notify-send -a SM4L -i dialog-error "SOLIDWORKS start" "$1"
  exit 1
}

if [[ -z "${SOLIDWORKS_PLATFORM_URL:-}" && -r "$url_file" ]]; then
  IFS= read -r SOLIDWORKS_PLATFORM_URL < "$url_file" || true
fi
[[ -n "${SOLIDWORKS_PLATFORM_URL:-}" ]] || fail "No platform URL: put yours in $url_file or set SOLIDWORKS_PLATFORM_URL"
export SOLIDWORKS_PLATFORM_URL

# The compass's SOLIDWORKS button needs the launcher. A dead port is what makes the site offer the launcher download.
if ! curl -s -m 2 -o /dev/null "$port"; then
  echo "Desktop Launcher is not answering; restarting sm4l-launcher.service"
  systemctl --user restart sm4l-launcher.service || fail "Could not restart sm4l-launcher.service (bin/install_units.sh installs it)"
  for _ in $(seq 60); do curl -s -m 2 -o /dev/null "$port" && break; sleep 2; done
  curl -s -m 2 -o /dev/null "$port" || fail "The Desktop Launcher did not come up on $port; see journalctl --user -u sm4l-launcher"
fi

# Firefox already open on the dedicated profile: hand it a new tab instead of a second instance.
if pgrep -u "$(id -u)" -f -- "--profile $profile" >/dev/null; then
  exec firefox --profile "$profile" --new-tab "$SOLIDWORKS_PLATFORM_URL"
fi
# Otherwise the identity-checked start, which writes the profile's Windows overrides first.
exec python3 -B "$root/launch_windows_browser.py"
