idf_component_register(SRCS ears.c ears_math.c ears_words.c INCLUDE_DIRS include)
target_compile_options(${COMPONENT_LIB} PRIVATE -O2 -Wno-misleading-indentation -Wno-maybe-uninitialized)
