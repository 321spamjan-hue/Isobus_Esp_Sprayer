# ESP-IDF "main" komponens: platformréteg (esp/), ISOBUS alkalmazás (app/), vezérlőmag (core/)
file(GLOB SPRAYER_SRCS
    "${CMAKE_CURRENT_LIST_DIR}/esp/*.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/app/*.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/core/*.cpp"
    # a hidraulikamodul kapcsolatának közös kódja (kódolás, séma-nevek)
    "${CMAKE_CURRENT_LIST_DIR}/../hidraulika/src/core/*.cpp")
idf_component_register(
    SRCS ${SPRAYER_SRCS}
    INCLUDE_DIRS "." "app" "esp" "../include" "../hidraulika/include" "../protocol"
    REQUIRES esp_wifi esp_event esp_netif nvs_flash esp_http_server app_update
             driver esp_timer esp_partition esp_system mbedtls esp_adc esp_eth)
# ISO 11783-6 object pool (bináris) és a webes felület (szöveg, lezáró \0-val)
target_add_binary_data(${COMPONENT_TARGET} "../generated/object_pool.iop" BINARY)
target_add_binary_data(${COMPONENT_TARGET} "../web/index.html" TEXT)
