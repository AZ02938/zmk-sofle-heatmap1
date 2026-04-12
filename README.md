# Eyelash Sofle — Custom ZMK Firmware

Custom ZMK firmware configuration for the Eyelash Sofle split wireless mechanical keyboard. Forked from [carlosedp/zmk-sofle](https://github.com/carlosedp/zmk-sofle) with additional features:

## What's Different From Upstream

| Feature | Upstream | This Fork |
|---------|----------|-----------|
| **Per-key layer RGB** | Single-color underglow | LEDs change color based on the active layer (visual learning aid) |
| **Heatmap RGB effect** | Not available | Keys glow cold-to-hot based on typing frequency (QMK-style with neighbor spread) |
| **BT profile ↔ layer** | Manual switching | Macros couple BT profile selection with base layer switching |
| **Layer name on peripheral** | Not shown | Right half display shows the active layer name, synced from central via BLE |
| **Android layout** | Gallium | Third base layout |
| **Peripheral display** | Animated gem | Clean status only (battery + connection + layer name) |

### How It Works

Custom firmware code lives in `config/` as a Zephyr module. Changes to ZMK core and the zmk-nice-oled display module are maintained as patch files in `patches/`, applied automatically by the build script before each build. No forks to maintain — patches are small and rebased when upstream updates.

```
config/
├── src/rgb_perkey.c              # Per-key layer color effect
├── src/rgb_heatmap.c             # Heatmap effect
├── src/peripheral_layer_state.c  # Layer state synced from central
├── include/rgb_perkey_map.h      # Layer → color mapping (editable)
├── Kconfig                       # Feature flags
└── zephyr/module.yml             # Zephyr module declaration

patches/
├── zmk/
│   ├── 0001-rgb-underglow-add-custom-effect-hooks.patch    # Hooks in RGB effect cycle
│   └── 0002-split-sync-layer-state-to-peripherals.patch    # BLE layer state sync
└── zmk-nice-oled/
    └── 0003-nice-oled-peripheral-layer-name-widget.patch   # Layer name on peripheral display
```

## Build Targets

| Artifact | Description |
|----------|-------------|
| `eyelash_sofle_dongle_central_dongle` | Central dongle (USB, ZMK Studio) |
| `eyelash_sofle_dongle_peripheral_left` | Left half (dongle mode, Nice View) |
| `eyelash_sofle_dongle_peripheral_right` | Right half (dongle mode, Nice View) |
| `eyelash_sofle_standalone_central_left` | Left half (standalone, ZMK Studio) |
| `eyelash_sofle_standalone_peripheral_right` | Right half (standalone, Nice View) |
| `eyelash_sofle_*_settings_reset` | Settings reset firmware |

## Building

Requires Podman or Docker.

```sh
# Build all firmware (auto-initializes, applies patches)
./build_local.sh build

# Build specific target
./build_local.sh build eyelash_sofle_dongle_peripheral_right

# List all targets
./build_local.sh list

# Faster incremental rebuild during development
INCREMENTAL=true ./build_local.sh build eyelash_sofle_dongle_peripheral_right

# Copy artifacts
./build_local.sh copy [destination]
```

Use `RUNTIME=docker` if you have Docker instead of Podman.

### Patches

Patches in `patches/<module>/` are applied automatically on `init`, `update`, and before every `build`. They are idempotent (already-applied patches are skipped). After running `west update`, patches are re-applied.

## Flashing

Press the reset switch inside the circular hole on the back of the keyboard. Double-click to enter bootloader mode — a USB drive appears where you copy the corresponding `.uf2` file.

### Dongle Pairing Order

When using the central dongle, pair the left half first, then the right half:

1. Flash the dongle, disconnect it
2. Flash both keyboard halves
3. Reconnect the dongle
4. Power on the left half, wait for the battery indicator
5. Power on the right half

## Layers

| Layer | Name | Description |
|-------|------|-------------|
| 0 | Windows | QWERTY for Windows/Linux |
| 1 | Win Fn | Function keys, navigation, RGB, mouse |
| 2 | Mac | QWERTY with Mac modifiers |
| 3 | Mac Fn | Mac function layer |
| 4 | Android | Alternative layout for Android |
| 5 | Android Fn | Android function layer |
| 6 | Utils | BT profiles, system reset, bootloader |

## RGB Effects

Cycle through effects with `&rgb_ug RGB_EFF` on any Fn layer:

1. **Solid** — single color
2. **Breathe** — pulsing brightness
3. **Spectrum** — hue rotation
4. **Swirl** — rainbow across LEDs
5. **Per-key layer** (default) — color changes with active layer
6. **Heatmap** — typing frequency visualization

## Credits

- Original firmware: [carlosedp/zmk-sofle](https://github.com/carlosedp/zmk-sofle)
- Display module: [mctechnology17/zmk-nice-oled](https://github.com/mctechnology17/zmk-nice-oled)
- ZMK firmware: [zmkfirmware/zmk](https://github.com/zmkfirmware/zmk)
