// config.h - Bo Sevana Buduras Malava, 15-inch Premium halo (36 spokes, 288 LEDs)
// D WOLF LABS. All hardware choices are here; the rest of the code should not need editing.
#pragma once

// ---------------- pins (match the perfboard layout) ----------------
#define PIN_LONG    D5   // data 1: the 18 long spokes  (9 LEDs each)
#define PIN_SHORT   D6   // data 2: the 18 short spokes (7 LEDs each)
#define PIN_RELAY   D1   // HIGH = relay on = strip supply on (via 2N2222A)
#define PIN_NTC     A0   // thermistor divider, ADC1 (works with Wi-Fi on)
#define PIN_STATUS  D2   // red status LED

// ---------------- LED layout ----------------
#define N_SPOKES    36
#define N_LONG      18
#define N_SHORT     18
#define LONG_LEN     9
#define SHORT_LEN    7
#define RINGS        9                      // ring 0 = innermost, ring 8 = outer rim
#define LONG_LEDS   (N_LONG * LONG_LEN)     // 162
#define SHORT_LEDS  (N_SHORT * SHORT_LEN)   // 126
#define COLOR_ORDER GRB                     // change to RGB if the colours look wrong

// Spoke numbering: spoke i sits at 10*i degrees clockwise from the TOP (seen from the front).
// Odd i = LONG spoke, even i = SHORT spoke. Long spoke 1 is i=3 (one o'clock, 30 deg),
// short spoke 1 is i=6 (right after long 2, which is i=5). The exact bottom (180 deg) is i=18.
#define LONG1_SPOKE   3
#define SHORT1_SPOKE  6

// ---------------- power ----------------
#define MAX_VOLTS     5
#define MAX_MILLIAMPS 8500      // LED current software limit; 5V 10A supply budget
#if MAX_MILLIAMPS > 9000
#error "LED current cap exceeds the planned 9A system budget"
#endif

// ---------------- thermistor protection ----------------
#define USE_NTC        1        // set 0 only for bench tests with no thermistor connected
#define NTC_R_FIXED    100000.0f // R3 on the board (ohms)
#define NTC_R0         100000.0f // 100K NTC at 25 C
#define NTC_BETA       3950.0f  // check the datasheet of your thermistor
#define TEMP_DIM_C     55.0f    // above this, brightness is halved
#define TEMP_CUT_C     65.0f    // above this, fade out and open the relay
#define TEMP_RESUME_C  50.0f    // relay may close again below this
#define STARTUP_GRACE_MS 3000   // ignore thermistor faults right after boot

// ---------------- wi-fi ----------------
#define AP_SSID_PREFIX  "BoSevana-Halo-"   // the last 4 characters of the MAC are added
#define AP_DEFAULT_PASS "WolfLabs"         // 8 characters minimum (Wi-Fi rule)

// ---------------- behaviour ----------------
#define TIME_UNKNOWN_HALO_ON 1  // no clock module: if the time is unknown (after a power cut) keep the halo ON
#define RELAY_SETTLE_MS      300
#define FADE_IN_S            1.2f
#define FADE_OUT_S           1.5f
#define FADE_OUT_FAST_S      0.4f   // used when the thermistor cut-off acts
#define FRAME_MS             25     // 40 frames per second

// ---------------- contact ----------------
#define WHATSAPP_NUMBER "94742305206"
