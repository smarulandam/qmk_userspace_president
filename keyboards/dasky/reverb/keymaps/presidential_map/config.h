// How long the splash screen stays visible before the photo slideshow starts (milliseconds).
// 2000 = 2 seconds minimum (hardcoded by the keyboard firmware). Increase to show it longer.
#define SPLASH_DURATION_MS 5000

// How long until the LEDs turn off when you stop typing (milliseconds). 3600000 = 1 hour.
#define LED_MATRIX_TIMEOUT 3600000

// How long until the screen turns off when idle (milliseconds). 0 means it stays on forever.
#define QUANTUM_PAINTER_DISPLAY_TIMEOUT 0

// Show a single solid color instead of animated rainbow effects.
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR

// The default color of the keys — steel blue.
// Change HUE to shift the color (0=red, 85=green, 148=blue, 213=pink).
// Change SAT to make it more grey (low) or vivid (high). Max 255.
// Change VAL to make it dimmer (low) or brighter (high). Max 255.
#define RGB_MATRIX_DEFAULT_HUE  148
#define RGB_MATRIX_DEFAULT_SAT  210
#define RGB_MATRIX_DEFAULT_VAL  120
