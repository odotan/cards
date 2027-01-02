idf_component_register(SRCS keys.c pin.c pin_tries.c pin_deal.c cardcopy.c payment.c solana.c xrp.c tron.c send.c parts.c seal.c live.c lang.c coins.c phrase.c story.c poem.c release.c INCLUDE_DIRS "." REQUIRES trezor_crypto mbedtls scrypt)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation -Wno-misleading-indentation)
