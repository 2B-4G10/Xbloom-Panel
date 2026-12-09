#!/usr/bin/env bash
# Behaviour check for the plain C++ modules (protocol, recipe library, cloud crypto, emoji, Hijri/prayers).
# Builds each golden test twice, against a reference commit and against the working
# tree, and compares the output. Any difference means behaviour changed.
#
#   test_native/run.sh [reference commit, default HEAD]
#
# Needs g++, ArduinoJson (ARDUINOJSON=dir with src/) and an mbedTLS build for the
# crypto test (MBEDTLS_INC=include dir, MBEDTLS_LIB=libmbedcrypto.a; skipped if unset).
set -euo pipefail
cd "$(dirname "$0")/.."
REF=${1:-HEAD}
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
git archive "$REF" src include | tar -x -C "$WORK"
JSON=${ARDUINOJSON:?set ARDUINOJSON to the ArduinoJson folder}/src
fail=0

run() {  # name, test file, sources...
  local name=$1 test=$2
  shift 2
  for side in ref new; do
    local root=. extra=()
    [ "$side" = ref ] && root=$WORK
    local srcs=()
    for s in "$@"; do srcs+=("$root/$s"); done
    [ -n "${MBEDTLS_INC:-}" ] && extra=(-I "$MBEDTLS_INC")
    g++ -O1 -w -std=c++17 -I "$root/include" -I "$JSON" "${extra[@]}" "$test" "${srcs[@]}" ${LIBS:-} -o "$WORK/$name.$side"
    "$WORK/$name.$side" >"$WORK/$name.$side.txt"
  done
  if cmp -s "$WORK/$name.ref.txt" "$WORK/$name.new.txt"; then
    echo "same      $name ($(wc -l <"$WORK/$name.new.txt") results)"
  else
    echo "CHANGED   $name"
    diff "$WORK/$name.ref.txt" "$WORK/$name.new.txt" | head -${DIFF_LINES:-20}
    fail=1
  fi
}

run protocol test_native/protocol_golden.cpp src/xbloom_protocol.cpp
run library test_native/library_golden.cpp src/library.cpp src/xbloom_protocol.cpp
if [ -n "${MBEDTLS_INC:-}" ] && [ -n "${MBEDTLS_LIB:-}" ]; then
  LIBS=$MBEDTLS_LIB run crypto test_native/crypto_golden.cpp src/cloud_crypto.cpp
else
  echo "skipped   crypto (set MBEDTLS_INC and MBEDTLS_LIB)"
fi
# Hijri date and prayer times: a direct check against known days (no reference build).
g++ -O1 -w -std=c++17 -I include test_native/islamic_test.cpp src/islamic.cpp -o "$WORK/islamic"
out=$("$WORK/islamic")
if grep -q "^2026-12-07  27 JUMADA II 1448" <<<"$out" && grep -q "^2025-03-01  1 RAMADAN 1446" <<<"$out" \
   && grep -q "Riyadh   FAJR 5:01 SUNRISE 6:25 DHUHR 11:45 ASR 14:45 MAGHRIB 17:05 ISHA 18:35" <<<"$out"; then
  echo "ok        islamic ($(wc -l <<<"$out") lines)"
else
  echo "FAILED    islamic"; echo "$out" | head -20; fail=1
fi
# Brew history: save/load round trip.
g++ -O1 -w -std=c++17 -I include -I "$JSON" test_native/history_test.cpp src/history.cpp -o "$WORK/history"
out=$("$WORK/history")
if [ "$out" = "$(printf 'ok=1 n=30 first=Recipe 34 ☕ last=Recipe 5 ☕\nagain=same\nbad=0')" ]; then
  echo "ok        history"
else
  echo "FAILED    history"; echo "$out"; fail=1
fi
# Brew timers: next start in Riyadh time on chosen days, due / missed, save/load, old file.
g++ -O1 -w -std=c++17 -I include -I "$JSON" test_native/brew_timer_test.cpp src/brew_timer.cpp -o "$WORK/brew_timer"
out=$("$WORK/brew_timer")
if [ "$out" = "$(printf 'weekday: 2\n6:30 tomorrow: 30600\n23:15 tonight: 4500\n22:00 now: 86400\nweekend: 203400\nweekdays: 30600\ntuesdays: 549000\nonce: 30600\ndue: 0 1 1 2\nsoonest: 9\nok=1 n=8 same=1 last=🍯 Honey 7\nv1: n=1 6:30 days=127\nbad=0')" ]; then
  echo "ok        brew timer"
else
  echo "FAILED    brew timer"; echo "$out"; fail=1
fi
# Settings backup: settings -> recipe -> cloud JSON -> recipe -> settings.
g++ -O1 -w -std=c++17 -I include -I "$JSON" test_native/settings_backup_test.cpp src/settings_backup.cpp src/library.cpp \
  src/xbloom_protocol.cpp -o "$WORK/backup"
out=$("$WORK/backup")
if grep -q "^same: yes" <<<"$out" && grep -q "valid: yes" <<<"$out" && grep -q "^junk: 0  partial: 1" <<<"$out"; then
  echo "ok        settings backup"
else
  echo "FAILED    settings backup"; echo "$out"; fail=1
fi
# Emoji: a direct check (no reference build). Needs LVGL's headers (LVGL=folder).
if [ -n "${LVGL:-}" ]; then
  gcc -O1 -w -c src/emoji_data.c -o "$WORK/emoji_data.o"
  g++ -O1 -w -std=c++17 -DLV_CONF_INCLUDE_SIMPLE -I include -I "$LVGL" -I "$LVGL/.." test_native/emoji_test.cpp src/emoji.cpp \
    "$WORK/emoji_data.o" -o "$WORK/emoji"
  if out=$("$WORK/emoji"); then echo "ok        emoji ($out)"; else echo "FAILED    emoji"; echo "$out" | head -20; fail=1; fi
else
  echo "skipped   emoji (set LVGL to the LVGL folder)"
fi
exit $fail
