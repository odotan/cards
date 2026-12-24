# ggwave (data over sound) by Georgi Gerganov, MIT licence, from github.com/ggerganov/ggwave at tag ggwave-v0.4.2.
# The files are copied unchanged; see external/SOURCES.md and external/HASHES.sha256.
idf_component_register(SRCS "src/ggwave.cpp" INCLUDE_DIRS "include" PRIV_INCLUDE_DIRS "src")
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized -Wno-format -O2)
