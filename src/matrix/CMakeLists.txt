# Module: matrix
# Public functions declared in include/cylph.h, implemented here.

target_sources(cylph PRIVATE matrix.c)

# --- Tests ---
if(CYLPH_BUILD_TESTS)
    add_executable(test_matrix tests/test_matrix.c)
    target_link_libraries(test_matrix PRIVATE
        cylph
        unity
    )
    add_test(NAME matrix COMMAND test_matrix)
endif()
