# Make config/include/ available globally so the patched ZMK source
# can find our headers (rgb_perkey_map.h, peripheral_layer_state.h).
zephyr_include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

if(CONFIG_CUSTOM_RGB_PERKEY OR CONFIG_CUSTOM_RGB_HEATMAP)
  zephyr_library_named(custom_rgb)
  zephyr_library_include_directories(
    ${APPLICATION_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
  )
endif()

if(CONFIG_CUSTOM_RGB_PERKEY)
  zephyr_library_sources(src/rgb_perkey.c)
endif()

if(CONFIG_CUSTOM_RGB_HEATMAP)
  zephyr_library_sources(src/rgb_heatmap.c)
endif()

if(CONFIG_SPLIT_LAYER_STATE_SYNC)
  if(NOT TARGET custom_rgb)
    zephyr_library_named(custom_rgb)
    zephyr_library_include_directories(
      ${APPLICATION_SOURCE_DIR}/include
      ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
  endif()
  zephyr_library_sources(src/peripheral_layer_state.c)
  zephyr_library_sources(src/peripheral_layer_event.c)
endif()

if(CONFIG_SPLIT_LAST_KEYCODE_SYNC)
  if(NOT TARGET custom_rgb)
    zephyr_library_named(custom_rgb)
    zephyr_library_include_directories(
      ${APPLICATION_SOURCE_DIR}/include
      ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
  endif()
  zephyr_library_sources(src/peripheral_last_keycode.c)
  zephyr_library_sources(src/peripheral_last_keycode_event.c)
  if(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    zephyr_library_sources(src/keycode_display.c)
  endif()
endif()

if(CONFIG_SPLIT_TYPING_STATS_SYNC)
  if(NOT TARGET custom_rgb)
    zephyr_library_named(custom_rgb)
    zephyr_library_include_directories(
      ${APPLICATION_SOURCE_DIR}/include
      ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
  endif()
  zephyr_library_sources(src/peripheral_typing_stats.c)
  zephyr_library_sources(src/peripheral_typing_stats_event.c)
endif()

if(CONFIG_LAYER_AWARE_BACKLIGHT)
  if(NOT TARGET custom_rgb)
    zephyr_library_named(custom_rgb)
    zephyr_library_include_directories(
      ${APPLICATION_SOURCE_DIR}/include
      ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
  endif()
  zephyr_library_sources(src/layer_backlight.c)
endif()
