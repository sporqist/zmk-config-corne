/*
 * SPDX-License-Identifier: MIT
 *
 * Fix for https://github.com/zmkfirmware/zmk/issues/3522 (ZMK v0.3 and main as of 2026-12).
 *
 * When a computer disconnects, ZMK reports "battery 0 %" for a keyboard half that doesn't exist
 * (source 234) and writes that past the end of its battery array. The linker sends the call
 * through here first (--wrap in CMakeLists.txt), and such events are dropped.
 *
 * Remove this file, and its lines in CMakeLists.txt, once the ZMK version in config/west.yml has
 * the fix (zmkfirmware/zmk#3556 or #3589).
 */

#include <errno.h>

#include <zmk/split/central.h>
#include <zmk/split/transport/central.h>

int __real_zmk_split_transport_central_peripheral_event_handler(
    const struct zmk_split_transport_central *transport, uint8_t source,
    struct zmk_split_transport_peripheral_event ev);

int __wrap_zmk_split_transport_central_peripheral_event_handler(
    const struct zmk_split_transport_central *transport, uint8_t source,
    struct zmk_split_transport_peripheral_event ev) {
    if (ev.type == ZMK_SPLIT_TRANSPORT_PERIPHERAL_EVENT_TYPE_BATTERY_EVENT &&
        source >= ZMK_SPLIT_CENTRAL_PERIPHERAL_COUNT) {
        return -EINVAL;
    }

    return __real_zmk_split_transport_central_peripheral_event_handler(transport, source, ev);
}
