# presidential_map — QMK Userspace

> 🦅 *For the President — thank you for your guidance, your patience, and everything you taught me.
> It was an honor to work with you. May this keyboard remind you that you left a mark. 🙌*

Custom QMK userspace for the **Dasky Reverb** keyboard containing the `presidential_map` keymap.

See [`keyboards/dasky/reverb/keymaps/presidential_map/README.md`](keyboards/dasky/reverb/keymaps/presidential_map/README.md) for full details on modifying the keymap, replacing photos, and flashing.

## Requirements

- [QMK CLI](https://docs.qmk.fm/#/newbs_getting_started)
- [QMK Firmware](https://github.com/qmk/qmk_firmware) cloned locally

## Build

```bash
cd qmk_userspace_president
QMK_USERSPACE=$(pwd) qmk compile -kb dasky/reverb -km presidential_map
```

Output: `.build/dasky_reverb_presidential_map.uf2`

## Flash

1. Enter bootloader: hold **BOOTSEL** on the Pico and plug in the keyboard (The button is behind the LED screen)
2. A USB drive named `RPI-RP2` will appear
3. Copy `dasky_reverb_presidential_map.uf2` to it — keyboard reboots automatically



