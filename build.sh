#!/bin/bash

set -e

if [ -z "$1" ]; then
  echo "Usage: $0 <keyboard_name>"
  exit 1
fi

if [ "$1" == "charma" ]; then
  echo "Building for Charma keyboard"
KEYBOARD_NAME="charma"
BOARD_NAME="seeeduino_xiao_ble"
ADDITIONAL_SHIELDS="rgbled_adapter"
fi

if [ "$1" == "corne" ]; then
  echo "Building for Corne keyboard"
KEYBOARD_NAME="corne"
BOARD_NAME="nice_nano_v2"
ADDITIONAL_SHIELDS=""
fi

if [ "$1" == "zen" ]; then
  echo "Building for Corne-ish Zen keyboard"
KEYBOARD_NAME="zen"
fi

if [ -z "$KEYBOARD_NAME" ]; then
  echo "Unknown keyboard: $1 (expected charma, corne or zen)"
  exit 1
fi

rm -rf .west

west init -l config_$KEYBOARD_NAME && west update
export "CMAKE_PREFIX_PATH=/keymap/zephyr:$CMAKE_PREFIX_PATH"

# The Zen is a board (one per half), not a shield, and builds against
# caksoylar's zen-v1+v2 ZMK fork (see config_zen/west.yml). Mirrors the old
# build_zen.yaml: no SHIELD, no extra cmake args. Each half is a different
# board, so settings_reset is built once per half.
if [ "$KEYBOARD_NAME" == "zen" ]; then
  mkdir -p /keymap/firmware/zen
  for side in left right; do
    west build -d /build/zen/${side} -p -b "corneish_zen_v2_${side}" \
      -s /keymap/zmk/app \
      -- -DZMK_CONFIG="/keymap/config_zen"

    west build -d /build/zen/${side}_settings_reset -p -b "corneish_zen_v2_${side}" \
      -s /keymap/zmk/app \
      -- -DSHIELD="settings_reset" \
      -DZMK_CONFIG="/keymap/config_zen"

    cp /build/zen/${side}/zephyr/zmk.uf2 /keymap/firmware/zen/corneish_zen_v2_${side}.uf2
    cp /build/zen/${side}_settings_reset/zephyr/zmk.uf2 /keymap/firmware/zen/corneish_zen_v2_${side}_settings_reset.uf2
  done
  exit 0
fi

west build -d /build/${KEYBOARD_NAME}/left -p -b "$BOARD_NAME" \
  -s /keymap/zmk/app \
  -- -DSHIELD="${KEYBOARD_NAME}_left ${ADDITIONAL_SHIELDS}" \
  -DZMK_CONFIG="/keymap/config_$KEYBOARD_NAME"

west build -d /build/${KEYBOARD_NAME}/right -p -b "$BOARD_NAME" \
  -s /keymap/zmk/app \
  -- -DSHIELD="${KEYBOARD_NAME}_right ${ADDITIONAL_SHIELDS}" \
  -DZMK_CONFIG="/keymap/config_$KEYBOARD_NAME"

west build -d /build/${BOARD_NAME}/settings_reset -p -b "$BOARD_NAME" \
  -s /keymap/zmk/app \
  -- -DSHIELD="settings_reset" \
  -DZMK_CONFIG="/keymap/config_$KEYBOARD_NAME"

mkdir -p /keymap/firmware/${KEYBOARD_NAME}
cp /build/${KEYBOARD_NAME}/left/zephyr/zmk.uf2 /keymap/firmware/${KEYBOARD_NAME}/${KEYBOARD_NAME}_left.uf2
cp /build/${KEYBOARD_NAME}/right/zephyr/zmk.uf2 /keymap/firmware/${KEYBOARD_NAME}/${KEYBOARD_NAME}_right.uf2
cp /build/${BOARD_NAME}/settings_reset/zephyr/zmk.uf2 /keymap/firmware/${KEYBOARD_NAME}/${BOARD_NAME}_settings_reset.uf2