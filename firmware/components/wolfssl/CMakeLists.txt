# wolfSSL (nur wolfCrypt) aus dem Submodul third_party/wolfssl.
# Eigene, schlanke Komponente statt des Registry-Pakets wolfssl/wolfssl: dort
# gibt es seit 5.8.2 (08/2025) keine neue Version. Siehe docs/entscheidungen.md.
#
# Ohne src/*.c (TLS): wolfSSH braucht nur wolfCrypt, HTTPS laeuft ueber mbedTLS.
# Aus port/Espressif nur die Speicherverwaltung (esp_mem.c): die
# HW-Beschleunigung ist aus (NO_ESP32_CRYPT, siehe ../../CMakeLists.txt).
set(WOLFSSL_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../third_party/wolfssl")
if(NOT EXISTS "${WOLFSSL_ROOT}/wolfssl/wolfcrypt/settings.h")
    message(FATAL_ERROR "wolfSSL-Quellen fehlen. Bitte ausfuehren: git submodule update --init --depth 1")
endif()

file(GLOB WOLFCRYPT_SRCS "${WOLFSSL_ROOT}/wolfcrypt/src/*.c")
# Diese Dateien werden von anderen per #include eingebunden.
list(FILTER WOLFCRYPT_SRCS EXCLUDE REGEX "/(misc|evp|evp_pk)\\.c$")

idf_component_register(
    SRCS ${WOLFCRYPT_SRCS} "esp_mem.c"
    INCLUDE_DIRS "include" "${WOLFSSL_ROOT}"
    REQUIRES lwip
    PRIV_REQUIRES esp_timer esp_hw_support
)
