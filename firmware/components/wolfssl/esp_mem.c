// Speicherverwaltung von wolfSSL fuer ESP-IDF (wc_debug_pvPortMalloc usw.).
// Die Herstellerdatei nennt einen enum-Wert "thread_local". Das ist unter GCC 15
// (C23) ein Schluesselwort, deshalb hier umbenannt, statt die Datei zu patchen.
#define thread_local wc_thread_local
#include "../../third_party/wolfssl/wolfcrypt/src/port/Espressif/esp_sdk_mem_lib.c"
