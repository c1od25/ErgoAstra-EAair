# Extend the receiver's private nanopb schema; use the manifest version for RPC 67.
set(messages "${CMAKE_BINARY_DIR}/lab-messages")
file(MAKE_DIRECTORY "${messages}/proto/zmk")
foreach(proto studio.proto meta.proto behaviors.proto keymap.proto
              studio.options.in behaviors.options.in keymap.options.in)
  configure_file("${ZEPHYR_ZMK_STUDIO_MESSAGES_MODULE_DIR}/proto/zmk/${proto}"
                 "${messages}/proto/zmk/${proto}" COPYONLY)
endforeach()
configure_file(/lab-tools/studio/proto/core.proto "${messages}/proto/zmk/core.proto" COPYONLY)
set(ZEPHYR_ZMK_STUDIO_MESSAGES_MODULE_DIR "${messages}")
file(WRITE "${messages}/firmware_release.h"
     "#define LAB_FIRMWARE_VERSION \"${FIRMWARE_VERSION}\"\n#define LAB_FIRMWARE_RELEASE_DATE \"\"\n")
target_include_directories(app PRIVATE "${messages}")
target_sources(app PRIVATE
    /lab-tools/studio/cdc_rpc_transport.c
    /lab-tools/src/studio/lab_firmware_info.c
    /lab-tools/src/studio/lab_sync_status.c
    /lab-tools/src/studio/lab_wireless_rpc.c)
