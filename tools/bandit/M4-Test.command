#!/bin/zsh
set -eu
cd "${0:A:h}/../.."
make -j1 build/bandit
export GRIDLOCK_SAVES='' NO_STILLS=1
print 'Bandit 427 · Metal · Ultra · 1920 × 1080 → 2560 × 1440 · 4× MSAA'
print 'Das Spiel läuft ohne Fenster. Spielstände sind deaktiviert.'
build/bandit metal "$PWD/build" 2560 180
print 'cover = Stand, drive = Stadtfahrt. Der Durchschnitt steht vor „fps“.'
print '„submit > 16.67 ms“ zählt längere Abstände zwischen zwei Bildeinreichungen.'
