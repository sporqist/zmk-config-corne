if(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
  target_sources(app PRIVATE src/split_battery_guard.c)
  zephyr_ld_options(-Wl,--wrap=zmk_split_transport_central_peripheral_event_handler)
endif()
