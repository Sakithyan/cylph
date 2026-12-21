# Example programs. They also run as tests, so they always stay up to date.

add_executable(demo demo.c)
target_link_libraries(demo PRIVATE cylph)
add_test(NAME demo COMMAND demo)
