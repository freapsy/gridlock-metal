#!/bin/zsh
# Installs or updates GRIDLOCK Blood in /Applications from the newest GitHub release:
#   curl -fsSL https://raw.githubusercontent.com/freapsy/gridlock-metal/main/update.sh | zsh
main() {
  emulate -L zsh
  local from=${GRIDLOCK_FROM:-https://github.com/freapsy/gridlock-metal/releases/latest/download}
  local apps=${GRIDLOCK_APPS:-/Applications} name="GRIDLOCK Blood.app" zip=GRIDLOCK-Blood.zip tmp sums old want
  local app=$apps/$name run=Contents/MacOS/gridlock
  fail() { print -u2 "$1"; return 1; }
  [[ $(uname -m) == arm64 ]] || { fail "GRIDLOCK Blood needs a Mac with Apple Silicon."; return 1; }
  [[ $(sw_vers -productVersion | cut -d. -f1) -ge 15 ]] || { fail "GRIDLOCK Blood needs macOS 15 or newer."; return 1; }
  sums=$(curl -fsSL "$from/SHA256SUMS") || { fail "GitHub could not be reached. Nothing was changed."; return 1; }
  want=$(awk '$2 == "gridlock" {print $1}' <<< $sums)
  [[ ${#want} == 64 ]] || { fail "The release is incomplete. Nothing was changed."; return 1; }
  # A matching executable alone cannot detect missing or damaged resources.
  if [[ -f $app/$run && $(shasum -a 256 < $app/$run | cut -c1-64) == $want ]] &&
      codesign --verify --deep --strict "$app" 2>/dev/null; then
    print "GRIDLOCK Blood is up to date."
    return 0
  fi
  pgrep -xq gridlock && { fail "Please quit the game first, then run this again."; return 1; }
  [[ -w $apps ]] || { fail "$apps is not writable for this user. Nothing was changed."; return 1; }
  tmp=$(mktemp -d "$apps/.gridlock-update.XXXXXX") || return 1  # on the same disk, so the swap is a rename
  {
    print "Downloading the newest version ..."
    curl -fL --progress-bar -o $tmp/$zip "$from/$zip" || { fail "The download failed. Nothing was changed."; return 1; }
    [[ $(shasum -a 256 < $tmp/$zip | cut -c1-64) == $(awk -v z=$zip '$2 == z {print $1}' <<< $sums) ]] || { fail "The download is damaged. Nothing was changed."; return 1; }
    ditto -x -k $tmp/$zip $tmp/new && codesign --verify --deep --strict "$tmp/new/$name" &&
      [[ $(shasum -a 256 < "$tmp/new/$name/$run" | cut -c1-64) == $want ]] || { fail "The app did not pass its check. Nothing was changed."; return 1; }
    pgrep -xq gridlock && { fail "Please quit the game first, then run this again."; return 1; }
    # Preserve a separately supplied cast before replacing a private build.
    local pack="$app/Contents/Resources/street-voices.bin"
    local support="$HOME/Library/Application Support/GRIDLOCK Blood"
    local bank="$support/street-voices.bin"
    if [[ -f $pack ]]; then
      if [[ ! -e $bank ]]; then
        [[ ! -L $pack && ! -L $bank ]] && codesign --verify --deep --strict "$app" &&
          mkdir -p "$support" && (umask 077; cp "$pack" "$tmp/voices") &&
          chmod 600 "$tmp/voices" && mv -n "$tmp/voices" "$bank" ||
          { fail "Could not preserve the local voice pack. The old app is unchanged."; return 1; }
      fi
      cmp -s "$pack" "$bank" ||
        { fail "Two different voice packs found. Keep both before updating. The old app is unchanged."; return 1; }
      print "Local voice pack retained."
    fi
    old=$tmp/old.app
    [[ ! -e $app ]] || mv "$app" $old || { fail "The old version could not be replaced."; return 1; }
    mv "$tmp/new/$name" "$app" || { [[ -e $old ]] && mv $old "$app"; fail "The new version could not be put in place, the old one is back."; return 1; }
    print "Installed: $app"
  } always { [[ -e $app ]] && rm -rf "$tmp" }  # never throw away the only copy
}
main
