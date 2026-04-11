# Make config/include/ available globally so the patched rgb_underglow.c
# can find rgb_perkey_map.h and other custom headers.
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
