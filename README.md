# Eyelash Sofle — Custom ZMK Firmware

Custom ZMK firmware configuration for the Eyelash Sofle split wireless mechanical keyboard. Forked from [carlosedp/zmk-sofle](https://github.com/carlosedp/zmk-sofle) with additional features:

## What's Different From Upstream

| Feature | Upstream | This Fork |
|---------|----------|-----------|
| **Per-key layer RGB** | Single-color underglow | LEDs change color based on the active layer |
| **Heatmap RGB effect** | Not available | Keys glow cold-to-hot based on typing frequency |
| **Peripheral display** | Animated gem | Typing dashboard with last key, WPM, layer name, HID lock indicators |
| **Layer-aware backlight** | Always on | PWM backlight toggles per layer (optional) |

### How It Works

Custom firmware code lives in `config/` as a Zephyr module. Changes to ZMK core and the zmk-nice-oled display module are maintained as patch files in `patches/`, applied automatically by the build script before each build. No forks to maintain — patches are small and rebased when upstream updates.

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

CI builds run automatically via GitHub Actions on push.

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
| 0 | LAYER0 | QWERTY base layer |
| 1 | layer1 | Function keys, navigation, RGB controls, mouse |
| 2 | — | BT profiles, output selection, system reset, bootloader |

## Kconfig Options

Custom options defined in `config/Kconfig`:

| Option | Default | Description |
|--------|---------|-------------|
| `CUSTOM_RGB_PERKEY` | n | Per-key layer color RGB effect |
| `CUSTOM_RGB_HEATMAP` | n | Typing frequency heatmap RGB effect |
| `CUSTOM_RGB_BRT_MAX` | 25 | Max brightness for custom RGB effects (0-100) |
| `SPLIT_LAYER_STATE_SYNC` | y | Sync layer state to peripherals via BLE |
| `SPLIT_LAST_KEYCODE_SYNC` | y | Sync last pressed keycode to peripherals |
| `SPLIT_TYPING_STATS_SYNC` | y | Sync WPM + keystroke count to peripherals |
| `LAYER_AWARE_BACKLIGHT` | n | Toggle PWM backlight per layer |

## RGB Effects

Cycle through effects with `&rgb_ug RGB_EFF` on layer 1:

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
