idf_component_register(SRCS keys.c payment.c parts.c seal.c live.c coins.c poem.c poem_data.c release.c INCLUDE_DIRS "." REQUIRES trezor_crypto mbedtls)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation)
