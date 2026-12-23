# wolfSSH aus dem Submodul third_party/wolfssh, siehe ../wolfssl/CMakeLists.txt.
set(WOLFSSH_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../third_party/wolfssh")
if(NOT EXISTS "${WOLFSSH_ROOT}/wolfssh/ssh.h")
    message(FATAL_ERROR "wolfSSH-Quellen fehlen. Bitte ausfuehren: git submodule update --init --depth 1")
endif()

file(GLOB WOLFSSH_SRCS "${WOLFSSH_ROOT}/src/*.c")
list(FILTER WOLFSSH_SRCS EXCLUDE REGEX "/misc\\.c$")

idf_component_register(
    SRCS ${WOLFSSH_SRCS}
    INCLUDE_DIRS "${WOLFSSH_ROOT}"
    REQUIRES lwip wolfssl
    PRIV_REQUIRES esp_timer
)
