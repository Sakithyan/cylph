# Module: ops
# Element-wise operations on arrays.

target_sources(cylph PRIVATE ops.c)

# --- Tests ---
if(CYLPH_BUILD_TESTS)
    add_executable(test_ops tests/test_ops.c)
    target_link_libraries(test_ops PRIVATE
        cylph
        unity
    )
    add_test(NAME ops COMMAND test_ops)
endif()
