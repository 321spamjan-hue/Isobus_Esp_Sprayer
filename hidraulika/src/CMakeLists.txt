# ESP-IDF "main" komponens: platformréteg (esp/) és a vezérlőmag (core/)
file(GLOB HYDRO_SRCS
    "${CMAKE_CURRENT_LIST_DIR}/esp/*.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/core/*.cpp")
idf_component_register(
    SRCS ${HYDRO_SRCS}
    INCLUDE_DIRS "." "esp" "../include"
    REQUIRES esp_wifi esp_event esp_netif nvs_flash esp_http_server app_update driver esp_timer esp_system)
# a webes felület (szöveg, lezáró \0-val)
target_add_binary_data(${COMPONENT_TARGET} "../web/index.html" TEXT)
