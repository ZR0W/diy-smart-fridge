#ifndef NANO_WIFI_TIME_PING_CONFIG_H
#define NANO_WIFI_TIME_PING_CONFIG_H

/** Interval between POST /timeping calls (ms). */
#define TIMEPING_INTERVAL_MS 2000UL

/** Must match Flask route in pc_receiver/app.py. */
#define TIMEPING_PATH "/timeping"

#endif
