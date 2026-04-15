# presidential_map — Dasky Reverb Keymap

> 🦅 *For the President — thank you for your guidance, your patience, and everything you taught me.
> It was an honor to work with you. May this keyboard remind you that you left a mark. 🙌*

Custom keymap for the [Dasky Reverb](https://mechboards.co.uk/products/reverb-kit) keyboard. 
On boot it cycles through 3 photos on the round display for 10 seconds each, then switches to the default Reverb UI (WPM, scan rate, key counter).

## Modifying the keymap

Open `keymap.c`. The keys are defined in the `keymaps` array — one block per layer. Each row in the ASCII diagram above the layer matches a row in the code.

- `_______` means the key is transparent (falls through to the layer below)
- `XXXXXXX` means the key is disabled
- Full list of key codes: https://docs.qmk.fm/keycodes

To change how long each photo stays on screen, edit `SPLASH_DURATION_MS` and the `10000` value in `display_task_user()` in the same file (milliseconds).

To change the key color, edit `RGB_MATRIX_DEFAULT_HUE/SAT/VAL` in `config.h`.

## Replacing the photos

Photos live in `graphics/image_1.qgf.c/h`, `image_2.qgf.c/h`, `image_3.qgf.c/h`.

To swap one out:

1. Resize your PNG to **240×240 px**
2. Convert it (run from `qmk_firmware` root):
   ```bash
   qmk painter-convert-graphics -f pal256 -i your_image.png -o <path_to_this_keymap>/graphics/
   ```
3. Rename the output files to `image_1.qgf.c/.h` (or 2/3) and replace the symbol name inside:
   ```bash
   sed -i '' 's/gfx_your_image/gfx_image_1/g' graphics/image_1.qgf.c graphics/image_1.qgf.h
   ```

> Use `pal256` format — `rgb565` is too large for the RP2040 flash.

## Build

```bash
cd qmk_userspace_president
QMK_USERSPACE=$(pwd) qmk compile -kb dasky/reverb -km presidential_map
```

Output: `.build/dasky_reverb_presidential_map.uf2`

## Flash

1. Enter bootloader: hold **BOOTSEL** on the Pico and plug in the keyboard
2. A USB drive named `RPI-RP2` will appear
3. Copy `dasky_reverb_presidential_map.uf2` to it — keyboard reboots automatically
